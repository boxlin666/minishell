#!/usr/bin/env python3

import subprocess
import time
import os
import sys

# --- Configuration ---
MINISHELL_PATH = "./minishell"
VALGRIND_LOG = "valgrind_report.txt"
# Valgrind 运行所有命令可能需要更长时间
PROCESS_TIMEOUT = 10.0

# --- Test Cases ---
TEST_COMMANDS = [
    "ls -l",
    # "echo 'hello' > outfile.txt",
    # "cat < outfile.txt",
    # "echo ' world' >> outfile.txt",
    # "cat < outfile.txt | grep hello",
    # "ls | grep 'minishell' | wc -l",
    # "cat < non_existent_file",
    # "> existing_file_to_truncate",
    # "cat < outfile.txt > outfile2.txt",
    # "cat << EOF\nhello\nEOF",
    # 我们不再需要 'exit'，因为 communicate() 会自动关闭 stdin (EOF)
    # "exit"
]

# --- Helper Functions ---

def clean_logs():
    """Removes old log files before the test."""
    if os.path.exists(VALGRIND_LOG):
        os.remove(VALGRIND_LOG)
    if os.path.exists("outfile.txt"):
        os.remove("outfile.txt")
    if os.path.exists("outfile2.txt"):
        os.remove("outfile2.txt")
    if os.path.exists("existing_file_to_truncate"):
        os.remove("existing_file_to_truncate")
    try:
        with open("existing_file_to_truncate", "w") as f:
            f.write("delete me")
    except IOError as e:
        print(f"Warning: Could not create test file: {e}")


def run_tests():
    """Starts minishell with Valgrind and feeds it all commands at once."""

    valgrind_command = [
        "valgrind",
        "--leak-check=full",
        "--show-leak-kinds=all",
        "--track-fds=yes",
        "--trace-children=yes",
        "--suppressions=readline.supp",
        # --- 关键修改 (移除) ---
        # 我们不再让 Valgrind 直接写入文件
        # "--log-file=" + VALGRIND_LOG,
        # ------------------------
        MINISHELL_PATH
    ]

    print(f"🚀 Starting test runner for '{MINISHELL_PATH}'...")
    print(f"   Valgrind log will be captured from stderr and saved to '{VALGRIND_LOG}'")

    # 将所有命令合并成一个由换行符分隔的字符串
    all_commands = "\n".join(TEST_COMMANDS) + "\n"

    print("   Sending all commands in non-interactive mode...")
    # 打印我们将要发送的命令，以便调试
    print("--- Begin Commands ---")
    print(all_commands.strip())
    print("---- End Commands ----")

    stdout_data = ""
    stderr_data = "" # Valgrind 的报告将在这里

    try:
        process = subprocess.Popen(
            valgrind_command,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE, # 捕获 stderr
            text=True,
            encoding='utf-8',
            errors='ignore'
        )

        # communicate() 会捕获 stdout 和 stderr
        stdout_data, stderr_data = process.communicate(
            input=all_commands,
            timeout=PROCESS_TIMEOUT
        )

        print("✅ Minishell process finished.")

    except FileNotFoundError:
        print(f"❌ Error: Could not find '{MINISHELL_PATH}'.")
        print("   Did you compile your project? (run 'make')")
        return False
    except subprocess.TimeoutExpired:
        print(f"❌ Error: Minishell timed out after {PROCESS_TIMEOUT}s.")
        print("   Your shell might be stuck in an infinite loop.")
        process.kill()
        stdout_data, stderr_data = process.communicate()
    except Exception as e:
        print(f"❌ An unexpected startup error occurred: {e}")
        return False
    finally:
        # --- 立即打印 STDERR (Valgrind 报告) ---
        if stderr_data:
            print("\n--- Process STDERR (Valgrind Report / Minishell Errors) ---")
            print(stderr_data.strip())
            print("----------------------------------------------------------\n")
        else:
            print("\n--- Process STDERR (Empty) ---")

        # --- 关键修改 (新增) ---
        # 将捕获的 stderr (Valgrind 报告) 写入文件
        # 这样 analyze_report() 就不需要修改了
        try:
            with open(VALGRIND_LOG, 'w', encoding='utf-8') as f:
                f.write(stderr_data)
            print(f"   Valgrind report (from stderr) saved to '{VALGRIND_LOG}'")
        except IOError as e:
            print(f"   Warning: Could not write Valgrind log file: {e}")
        # ------------------------

    return True


def analyze_report():
    """Parses the Valgrind log file for FD and memory leaks."""

    print(f"\n🔬 Analyzing Valgrind log: '{VALGRIND_LOG}'...")

    if not os.path.exists(VALGRIND_LOG):
        print("❌ Error: Valgrind log file was not created.")
        print("   Check the 'Process STDERR' output above for clues.")
        print("   Common causes: minishell segfaulted instantly, or permission issues.")
        return False # 这是一个严重错误

    log_content = ""
    try:
        with open(VALGRIND_LOG, 'r', encoding='utf-8', errors='ignore') as f:
            log_content = f.read()
    except IOError as e:
        print(f"❌ Error: Could not read log file '{VALGRIND_LOG}': {e}")
        return False

    if not log_content:
        print("🟡 Warning: Log file is empty. Minishell or Valgrind may have crashed.")
        # 如果 stderr 为空，这本身可能就是一个问题，但不一定是泄漏
        return False # 视为分析失败

    # 检查 Valgrind 是否报告了内存错误 (如段错误)
    if "Invalid read" in log_content or "Invalid write" in log_content or "segmentation fault" in log_content:
        print("🔴 Fatal Error Detected (e.g., Segfault)! Check log for details.")
        # 即使有段错误，我们仍然继续检查泄露

    fd_summary_found = False
    memory_leak_found = False
    fd_leak_found = False

    # 检查内存泄露
    # 我们要查找 *minishell* 进程 (而不是 ls) 的报告
    # Valgrind 会为每个子进程生成报告，我们需要找到我们关心的那一个
    # 一个简单的技巧：真正的泄漏报告通常包含 "definitely lost"

    # 改进：查找所有进程的 "LEAK SUMMARY"
    leak_summaries = log_content.split("LEAK SUMMARY:")

    # 第一个 "LEAK SUMMARY:" 之前的内容不包含泄漏信息
    if len(leak_summaries) > 1:
        # 检查 minishell (通常是第一个) 和所有子进程
        for summary in leak_summaries[1:]:
            if "definitely lost" in summary and "0 bytes in 0 blocks" not in summary:
                memory_leak_found = True
            if "indirectly lost" in summary and "0 bytes in 0 blocks" not in summary:
                memory_leak_found = True
            if "possibly lost" in summary and "0 bytes in 0 blocks" not in summary:
                memory_leak_found = True
    else:
        print("🟡 Warning: Could not find 'LEAK SUMMARY'.")

    if memory_leak_found:
        print("🔴 Memory Leak Detected! Check 'LEAK SUMMARY' in the log.")
    else:
        print("🟢 Memory Check OK: No leaks found in any process.")


    # 检查 FD 泄露
    # 我们只关心 minishell (父进程) 退出的情况
    # 子进程 (如 ls) 的 FD 报告是它自己的事 (或者反映了我们的继承 bug)
    # 我们需要找到 minishell 进程的 FD 报告

    # 简单的检查：检查任何进程的 FD 泄漏
    for line in log_content.splitlines():
        if "FILE DESCRIPTORS:" in line:
            fd_summary_found = True
            # print(f"   Found FD summary: {line.strip()}") # 有点吵
            try:
                parts = line.split()
                open_fds = int(parts[-4])

                # Valgrind --trace-children=yes 会报告子进程。
                # 即使 ls 只有 3 个 FD，minishell 退出时也应该只有 3 个。
                if open_fds > 3:
                    fd_leak_found = True
                    print(f"🔴 FD Leak Detected! Found a process with {open_fds} open FDs. Should be 3.")
            except (ValueError, IndexError):
                print(f"   Warning: Could not parse FD summary line: {line}")

    if not fd_summary_found:
        print("🟡 Warning: Could not find 'FILE DESCRIPTORS' summary line.")
    elif not fd_leak_found:
         print(f"🟢 FD Check OK: All processes exited with 3 FDs (stdin, stdout, stderr).")


    # --- Final Verdict ---
    if not memory_leak_found and not fd_leak_found:
        print("\n🎉 Success! No memory or file descriptor leaks detected.")
        return True
    else:
        print(f"\n❌ Failure: Leaks detected. Review '{VALGRIND_LOG}' for full details.")
        return False

# --- Main execution ---
if __name__ == "__main__":
    clean_logs()

    run_success = run_tests()

    if not run_success:
        # 如果 run_tests 失败 (例如找不到文件, 超时),
        # 它已经打印了错误。我们仍然尝试分析日志。
        print("   Test runner failed, attempting to analyze partial log anyway...")

    if not analyze_report():
        sys.exit(1)

    sys.exit(0)
