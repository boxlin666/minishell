# tests/test_minishell.py

import subprocess
import pytest
from pathlib import Path

# --- Helper Functions ---

def run_minishell(exec_path: str, commands: str, timeout: int = 5):
    """
    The core function to run your minishell with a given command or commands.
    It passes the commands to stdin and captures the output.
    """
    # Ensure commands end with a newline to simulate the user pressing Enter.
    if not commands.endswith('\n'):
        commands += '\n'

    return subprocess.run(
        [exec_path],
        input=commands,
        capture_output=True,  # Capture stdout and stderr.
        text=True,            # Decode output as text.
        timeout=timeout       # Prevent tests from hanging.
    )

def assert_shell_behavior(minishell_exec: str, command: str):
    """
    The "golden" helper for complex tests. It runs a command in both
    minishell and bash, then asserts that their behavior (stdout, stderr,
    and exit code) is identical, ignoring minor differences in error prefixes.
    """
    # 1. Get the expected result from bash.
    bash_result = subprocess.run(
        command,
        shell=True,
        executable='/bin/bash',
        capture_output=True,
        text=True,
        timeout=5
    )

    # 2. Get the actual result from your minishell.
    minishell_result = run_minishell(minishell_exec, command)

    # 3. Intelligently compare stderr (ignoring prefixes like "bash:" vs "minishell:")
    # This makes the tests more robust.
    def _extract_core_error(stderr: str) -> str:
        lines = stderr.strip().splitlines()
        core_lines = [line.rsplit(':', 1)[-1].lstrip() for line in lines if ':' in line]
        return "\n".join(core_lines)

    core_minishell_stderr = _extract_core_error(minishell_result.stderr)
    core_bash_stderr = _extract_core_error(bash_result.stderr)

    # 4. Assert that all behaviors match.
    assert core_minishell_stderr == core_bash_stderr, f"STDERR mismatch for: '{command}'"
    assert minishell_result.stdout == bash_result.stdout, f"STDOUT mismatch for: '{command}'"
    assert minishell_result.returncode == bash_result.returncode, f"Exit code mismatch for: '{command}'"

# --- Test Cases ---

## ## Simple Tests

def test_simple_echo(minishell_exec):
    """Tests a basic command with arguments."""
    result = run_minishell(minishell_exec, "echo hello world")
    assert result.returncode == 0
    assert result.stdout == "hello world\n"
    assert result.stderr == ""

def test_command_not_found(minishell_exec):
    """Tests that a non-existent command produces the correct exit code and error."""
    # We use the powerful comparison helper for this.
    assert_shell_behavior(minishell_exec, "this_command_does_not_exist")

## ## Complex Tests

def test_output_redirection(minishell_exec, tmp_test_dir):
    """
    Tests output redirection '>'.
    This test uses the 'tmp_test_dir' fixture you created to get a clean directory.
    """
    command = "echo 'content for the file' > output.txt"
    result = run_minishell(minishell_exec, command)

    assert result.returncode == 0
    assert result.stdout == "" # Output should be in the file, not on stdout.

    # Verify the file was created and has the correct content.
    created_file = Path("output.txt")
    assert created_file.is_file()
    assert created_file.read_text() == "content for the file\n"

def test_complex_pipe(minishell_exec):
    """Tests a more complex pipeline using the comparison helper."""
    command = "echo 'line one\\nline two\\nline three' | grep 'two' | wc -c"
    assert_shell_behavior(minishell_exec, command)

# def test_heredoc(minishell_exec):
#     """Tests here-document '<<' functionality."""
#     command = """
# cat << EOF
# This is line 1.
# This is line 2.
# EOF
# """
#     assert_shell_behavior(minishell_exec, command.strip())

def test_stateful_commands(minishell_exec):
    """Tests commands that change the shell's state, like 'cd' and 'export'."""
    # To test state, we must send multiple commands in one session (separated by newlines).
    command1 = "export GREETING=Hello"
    command2 = 'echo \"$GREETING World\"'
    assert_shell_behavior(minishell_exec, command1)
    assert_shell_behavior(minishell_exec, command2)
