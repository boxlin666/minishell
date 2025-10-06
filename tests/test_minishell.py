# tests/test_minishell.py

import subprocess
import pytest

# ... (run_minishell 函数保持不变) ...
def run_minishell(exec_path: str, commands: str, timeout: int = 5):
    """
    在你的 minishell 中运行一个或多个命令。
    """
    if not commands.endswith('\n'):
        commands += '\n'

    return subprocess.run(
        [exec_path],
        input=commands,
        capture_output=True,
        text=True,
        timeout=timeout
    )


# --- 最终优化版的辅助函数 ---
def _extract_core_error(stderr: str) -> str:
    """
    从 stderr 输出中提取最核心的错误描述。
    这个版本通过查找每行最后一个冒号后的内容来工作，
    可以同时忽略程序名和 'line 1:' 这样的前缀。
    """
    lines = stderr.strip().splitlines()
    core_lines = []
    for line in lines:
        if ':' in line:
            # 使用 rsplit(':', 1) 从右边分割一次，取最后一部分
            core_message = line.rsplit(':', 1)[-1].lstrip()
            core_lines.append(core_message)
        else:
            core_lines.append(line)
    return "\n".join(core_lines)


# --- 对比函数 (无需任何改变) ---
def assert_shell_behavior(minishell_exec: str, command: str):
    """
    在 minishell 和 bash 中运行同一个命令，然后对比它们的行为。
    - 对 stdout 和 return code 进行严格的完全匹配。
    - 对 stderr 进行智能匹配，忽略程序名和行号等前缀。
    """
    # 1. 获取 bash 的标准结果
    bash_result = subprocess.run(
        command,
        shell=True,
        executable='/bin/bash',
        capture_output=True,
        text=True,
        timeout=5
    )

    # 2. 获取 minishell 的结果
    minishell_result = run_minishell(minishell_exec, command)

    # 3. 对比结果
    core_minishell_stderr = _extract_core_error(minishell_result.stderr)
    core_bash_stderr = _extract_core_error(bash_result.stderr)
    assert core_minishell_stderr == core_bash_stderr, \
        f"STDERR core message mismatch for command: '{command}'"

    assert minishell_result.stdout == bash_result.stdout, \
        f"STDOUT mismatch for command: '{command}'"
    assert minishell_result.returncode == bash_result.returncode, \
        f"Return code mismatch for command: '{command}'"

# --- 测试用例 ---
# 你可以利用 assert_shell_behavior 快速添加大量测试

def test_simple_echo(minishell_exec):
    """测试简单的 echo 命令"""
    assert_shell_behavior(minishell_exec, "echo hello world")

def test_command_not_found(minishell_exec):
    """测试一个不存在的命令"""
    assert_shell_behavior(minishell_exec, "this_is_not_a_real_command")

def test_simple_pipe(minishell_exec):
    """测试简单的管道"""
    assert_shell_behavior(minishell_exec, "echo 'line one\\nline two' | grep one")

# def test_output_redirection(minishell_exec):
#     """测试输出重定向 (需要 tmp_test_dir 来提供干净的目录)"""
#     assert_shell_behavior(minishell_exec, "echo 'content' > file.txt")
#     assert_shell_behavior(minishell_exec, "cat file.txt")

def test_exit_status_of_pipe(minishell_exec):
    """测试管道中命令失败的退出码"""
    assert_shell_behavior(minishell_exec, "cat non_existent_file | wc -l")
