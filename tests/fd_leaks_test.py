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
        "--log-file=" + VALGRIND_LOG,
        MINISHELL_PATH
    ]

    print(f"🚀 Starting test runner for '{MINISHELL_PATH}'...")
    print(f"   Log file will be: '{VALGRIND_LOG}'")

    # 将所有命令合并成一个由换行符分隔的字符串
    # communicate() 会一次性发送所有命令
    all_commands = "\n".join(TEST_COMMANDS) + "\n"

    print("   Sending all commands in non-interactive mode...")
    # 打印我们将要发送的命令，以便调试
    print("--- Begin Commands ---")
    print(all_commands.strip())
    print("---- End Commands ----")

    stdout_data = ""
    stderr_data = ""

    try:
        process = subprocess.Popen(
            valgrind_command,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            encoding='utf-8',
            errors='ignore'
        )

        # --- 关键改动 ---
        # communicate() 会：
        # 1. 将 all_commands 写入 stdin
        # 2. 关闭 stdin (发送 EOF)
        # 3. 等待进程终止 (有超时)
        # 4. 完美地捕获 stdout 和 stderr，即使进程崩溃
        stdout_data, stderr_data = process.communicate(
            input=all_commands,
            timeout=PROCESS_TIMEOUT
        )
        # -------------------

        print("✅ Minishell process finished.")

    except FileNotFoundError:
        print(f"❌ Error: Could not find '{MINISHELL_PATH}'.")
        print("   Did you compile your project? (run 'make')")
        return False
    except subprocess.TimeoutExpired:
        print(f"❌ Error: Minishell timed out after {PROCESS_TIMEOUT}s.")
        print("   Your shell might be stuck in an infinite loop.")
        process.kill()
        # 即使超时，也要获取残留的输出
        stdout_data, stderr_data = process.communicate()
    except Exception as e:
        print(f"❌ An unexpected startup error occurred: {e}")
        return False
    finally:
        # --- 立即打印 STDERR ---
        # 这是最重要的调试信息。
        # 如果 minishell 崩溃，valgrind 的崩溃报告会在这里。
        if stderr_data:
            print("\n--- Process STDERR (Valgrind/Minishell Errors) ---")
            print(stderr_data.strip())
            print("--------------------------------------------------\n")
        # ----------------------------

    return True


def analyze_report():
    """Parses the Valgrind log file for FD and memory leaks."""

    print(f"\n🔬 Analyzing Valgrind log: '{VALGRIND_LOG}'...")

    if not os.path.exists(VALGRIND_LOG):
        print("❌ Error: Valgrind log file was not created.")
        print("   Check the 'Process STDERR' output above for clues.")
        print("   Common causes: minishell segfaulted instantly, or permission issues.")
        return False # 这是一个严重错误

    with open(VALGRIND_LOG, 'r') as f:
        log_content = f.read()

    # 检查 Valgrind 是否报告了内存错误 (如段错误)
    if "Invalid read" in log_content or "Invalid write" in log_content or "segmentation fault" in log_content:
        print("🔴 Fatal Error Detected (e.g., Segfault)! Check log for details.")
        # 即使有段错误，我们仍然继续检查泄露

    fd_summary_found = False
    memory_leak_found = False
    fd_leak_found = False

    # 检查内存泄露
    if "no leaks are possible" not in log_content:
        if "definitely lost" in log_content or "possibly lost" in log_content:
            memory_leak_found = True
            print("🔴 Memory Leak Detected! Check 'LEAK SUMMARY' in the log.")
    else:
        print("🟢 Memory Check OK: No leaks are possible.")

    # 检查 FD 泄露
    for line in log_content.splitlines():
        if "FILE DESCRIPTORS:" in line:
            fd_summary_found = True
            print(f"   Found FD summary: {line.strip()}")
            try:
                parts = line.split()
                open_fds = int(parts[-4])

                if open_fds > 3:
                    fd_leak_found = True
                    print(f"🔴 FD Leak Detected! Found {open_fds} open FDs. Should be 3.")
                else:
                    print(f"🟢 FD Check OK. Found {open_fds} open FDs (stdin, stdout, stderr).")

            except (ValueError, IndexError):
                print(f"   Warning: Could not parse FD summary line: {line}")

    if not fd_summary_found:
        print("🟡 Warning: Could not find 'FILE DESCRIPTORS' summary line.")
        print("   This is unusual. Check the log file for errors.")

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

    if not run_tests():
        # 如果 run_tests 失败 (例如找不到文件, 超时),
        # 它已经打印了错误。我们仍然尝试分析日志。
        print("   Test runner failed, attempting to analyze partial log anyway...")

    if not analyze_report():
        sys.exit(1)

    sys.exit(0)
