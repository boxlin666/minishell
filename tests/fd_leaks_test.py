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
    # "ls -l",
    "echo 'hello' > outfile.txt",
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
        return False

    log_content = ""
    try:
        with open(VALGRIND_LOG, 'r', encoding='utf-8', errors='ignore') as f:
            log_content = f.read()
    except IOError as e:
        print(f"❌ Error: Could not read log file '{VALGRIND_LOG}': {e}")
        return False

    if not log_content:
        print("🟡 Warning: Log file is empty. Minishell or Valgrind may have crashed.")
        return False

    # 检查段错误等
    if "Invalid read" in log_content or "Invalid write" in log_content or "segmentation fault" in log_content:
        print("🔴 Fatal Error Detected (e.g., Segfault)! Check log for details.")
        # 即使有段错误，我们仍然继续检查泄露

    # --- 内存泄露检查 ---
    memory_leak_found = False
    leak_summaries = log_content.split("LEAK SUMMARY:")
    if len(leak_summaries) > 1:
        for summary in leak_summaries[1:]:
            if "definitely lost" in summary and "0 bytes in 0 blocks" not in summary:
                memory_leak_found = True
            if "indirectly lost" in summary and "0 bytes in 0 blocks" not in summary:
                memory_leak_found = True
            if "possibly lost" in summary and "0 bytes in 0 blocks" not in summary:
                memory_leak_found = True
    else:
        # 如果连摘要都找不到，说明 valgrind 没正常运行
        print("🟡 Warning: Could not find 'LEAK SUMMARY'. This is highly unusual.")
        memory_leak_found = True # 视为一种失败

    if not memory_leak_found:
        print("🟢 Memory Check OK: No leaks found in any process.")
    else:
        print("🔴 Memory Leak Detected or summary missing!")

    # --- FD 泄露检查 (已修复) ---
    fd_summaries_found = 0
    fd_leak_found = False

    for line in log_content.splitlines():
        if "FILE DESCRIPTORS:" in line:
            fd_summaries_found += 1
            print(f"   Analyzing FD summary: {line.strip()}") # 打印出它正在分析的行
            try:
                parts = line.split()

                # 关键修复 #1: 正确的索引是 [3]
                # '==64335==', 'FILE', 'DESCRIPTORS:', '3', 'open', ...
                open_fds = int(parts[3])

                if open_fds > 3:
                    fd_leak_found = True
                    print(f"🔴 FD Leak Detected! Found {open_fds} open FDs. Should be 3.")

            except (ValueError, IndexError) as e:
                # 关键修复 #2: 如果解析失败，这本身就是一种错误！
                print(f"   ❌ Error: Could not parse FD summary line. (Exception: {e})")
                fd_leak_found = True # 必须将 fd_leak_found 设为 True

    if fd_summaries_found == 0:
        print("🟡 Warning: Could not find 'FILE DESCRIPTORS' summary line.")
        fd_leak_found = True # 找不到摘要也是一种失败
    elif not fd_leak_found:
        print(f"🟢 FD Check OK. Parsed {fd_summaries_found} summaries, all OK (3 FDs or less).")

    # --- Final Verdict ---
    # 修复 C 代码后，你唯一的问题就是这个脚本
    if not memory_leak_found and not fd_leak_found:
        print("\n🎉 Success! No memory or file descriptor leaks detected.")
        return True
    else:
        print(f"\n❌ Failure: Leaks or analysis errors detected. Review '{VALGRIND_LOG}'.")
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
