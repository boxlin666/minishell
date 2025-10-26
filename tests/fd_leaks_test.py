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
    # "echo 'hello' > outfile",
    # "cat < outfile.txt",
    # "echo ' world' >> outfile",
    # "cat < outfile | wc -l",
    # "ls | wc -w | wc -l",
    # "cat < non_existent_file",
    # "cat < outfile.txt > outfile2.txt",
    # "> outfile",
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
            print("\n--- Process STDERR (Valgrind Report / MinIShell Errors) ---")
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

# -----------------------------------------------------------------
# -------------------- 函数已更新 --------------------
# -----------------------------------------------------------------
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

    # --- 内存泄露检查 (这部分逻辑已修复，保持不变) ---
    memory_leak_found = False # 默认为 False (乐观)

    # 检查 'All heap blocks were freed' (完美情况)
    if "All heap blocks were freed -- no leaks are possible" in log_content:
        print("🟢 Memory Check OK: Valgrind confirms all heap blocks were freed.")
        memory_leak_found = False

    # 否则，检查 'LEAK SUMMARY:' (有泄漏或有 'still reachable' 的情况)
    elif "LEAK SUMMARY:" in log_content:
        print("   Found 'LEAK SUMMARY:', analyzing details...")
        leak_summaries = log_content.split("LEAK SUMMARY:")

        for summary in leak_summaries[1:]:
            if "definitely lost:" in summary and "0 bytes in 0 blocks" not in summary.split("definitely lost:")[1].strip():
                memory_leak_found = True
            if "indirectly lost:" in summary and "0 bytes in 0 blocks" not in summary.split("indirectly lost:")[1].strip():
                memory_leak_found = True
            if "possibly lost:" in summary and "0 bytes in 0 blocks" not in summary.split("possibly lost:")[1].strip():
                memory_leak_found = True
            if "still reachable:" in summary and "0 bytes in 0 blocks" not in summary.split("still reachable:")[1].strip():
                print("   Warning: 'still reachable' leaks detected.")
                memory_leak_found = True

        if not memory_leak_found:
            print("🟢 Memory Check OK: 'LEAK SUMMARY' found, but all leak categories are 0.")
        else:
            print("🔴 Memory Leak Detected: 'LEAK SUMMARY' reported lost blocks.")

    # 如果两者都不存在 (最坏情况)
    else:
        print("🟡 Warning: Could not find 'LEAK SUMMARY:' or 'All heap blocks freed' line.")
        print("   This is highly unusual. Valgrind may have failed to run.")
        memory_leak_found = True # 视为失败

    # --- FD 泄露检查 (关键修复) ---
    fd_summaries_found = 0
    fd_leak_found = False
    minishell_summary_found = False
    minishell_pid = None

    log_lines = log_content.splitlines()

    # --- 修复 1: 首先找到 minishell 的 PID ---
    for line in log_lines:
        if MINISHELL_PATH in line and "Command:" in line:
            try:
                minishell_pid = line.split('==')[1]
                print(f"   Found Minishell PID: {minishell_pid}")
                break
            except Exception:
                pass # 忽略解析错误

    if minishell_pid is None:
        print(f"🟡 Warning: Could not determine PID for '{MINISHELL_PATH}'. FD check will be less precise.")

    # --- 修复 2: 遍历所有行，应用新的检查规则 ---
    for line in log_lines:
        # 规则 A: 检查所有进程是否有从父进程继承的 FD (子进程泄漏的明确信号)
        if "<inherited from parent>" in line:
            fd_leak_found = True
            print(f"🔴 FD Leak Detected: Child process inherited FD: {line.strip()}")

        # 规则 B: 详细检查 'FILE DESCRIPTORS' 摘要行
        if "FILE DESCRIPTORS:" in line:
            fd_summaries_found += 1
            print(f"   Analyzing FD summary: {line.strip()}")
            try:
                parts = line.split()
                pid = line.split('==')[1]    # '==12345==' -> '12345'
                open_fds = int(parts[3])     # '3'
                std_fds_info = parts[5]    # '(3'

                # 规则 C: 对 minishell 主进程进行严格检查
                if pid == minishell_pid:
                    minishell_summary_found = True
                    if open_fds != 3 or std_fds_info != "(3":
                        fd_leak_found = True
                        print(f"🔴 FD Leak Detected in Minishell (PID {pid}): Expected '3 open (3 std)', but got '{open_fds} open {std_fds_info} std)'.")

                # 规则 D: 对 *任何* 进程的后备检查
                elif open_fds > 3:
                    fd_leak_found = True
                    print(f"🔴 FD Leak Detected in Child (PID {pid}): Found {open_fds} open FDs. (Should be <= 3)")

            except (ValueError, IndexError, TypeError) as e:
                print(f"   ❌ Error: Could not parse FD summary line. (Exception: {e})")
                fd_leak_found = True # 解析失败是一种失败

    if fd_summaries_found == 0:
        print("🟡 Warning: Could not find 'FILE DESCRIPTORS' summary line.")
        fd_leak_found = True # 找不到摘要也是一种失败

    # 规则 E: 确保我们 *确实* 检查了 minishell 进程
    if minishell_pid and not minishell_summary_found:
         print(f"🟡 Warning: Found Minishell PID ({minishell_pid}) but could not find its FD summary line.")
         fd_leak_found = True

    elif not fd_leak_found:
        print(f"🟢 FD Check OK. Parsed {fd_summaries_found} summaries. No leaks inherited by children, and Minishell exited cleanly.")

    # --- Final Verdict ---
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
