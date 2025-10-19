# tests/test_minishell.py
import pexpect
import pytest
from pathlib import Path
import re

# --- Test Case Definitions ---
INTERACTIVE_TEST_CASES = [
    # --- 1. Basic Built-ins and Commands ---
    ("simple_echo", ["echo hello world"]),
    # ("echo_with_n_flag", ["echo -n no newline"]),
    ("simple_pwd", ["pwd"]),
    # ("cd_and_pwd", ["mkdir test_dir", "cd test_dir", "pwd"]),
    ("cd_to_parent", ["mkdir -p a/b", "cd a/b", "cd ..", "pwd"]),
    # ("env_basic", ["env"]),
    ("combined tests", ["touch tmp_x_file1", "tmp_x_file1","echo $?","./tmp_x_file1","echo $?","export PATH=$HOME","echo $PATH","tmp_x_file1","echo $?","./tmp_x_file1","echo $?","unset PATH","tmp_x_file1","echo $?","./tmp_x_file1","echo $?","echo 42","/bin/rm -f tmp_x_file1"]),
    # --- 2. Environment Variables (export, unset) ---
    # ("single_export", ["export"]),
    ("export_and_echo", ["export VAR1=first", "echo $VAR1"]),
    ("export_overwrite", ["export VAR_OW=A", "export VAR_OW=B", "echo $VAR_OW"]),
    ("unset_variable", ["export TEMP_VAR=hello", "unset TEMP_VAR", "echo $TEMP_VAR"]),
    ("unset_PATH", ["unset PATH", "pwd","cd /bin", "ls | wc -l"]),
    # ("export_no_value", ["export NO_VAL", "env | grep NO_VAL"]),

    # --- 3. Quotes and Variable Expansion ---
    ("double_quotes_expansion", ['export D_QUOTE="world"', 'echo "hello $D_QUOTE"']),
    ("single_quotes_no_expansion", ['export S_QUOTE="world"', 'echo \'hello $S_QUOTE\'']),
    ("undefined_var", ["echo $THIS_VAR_IS_NOT_SET"]),
    ("exit_status_success", ["/bin/true", "echo $?"]),
    ("exit_status_failure", ["/bin/false", "echo $?"]),
    ("echo space var", ['echo "   $   "']),
    ("echo vars", ['echo "$USER$HOME"']),
    #("echo vars with dollar", ['echo "$USER$HOME$"']),

    # --- 4. Pipes ---
    ("simple_pipe", ["echo 'abc' | grep b"]),
    # ("multiple_pipes", ["echo 'a test\nb test\nc other' | grep test | wc -l"]),
    # ("pipe_with_builtin", ["env | sort | head -n 5"]),

    # --- 5. Redirections ---
    ("redirect_stdout", ["echo 'content' > outfile.txt", "cat outfile.txt"]),
    ("redirect_stdout_append", ["echo 'line1' > append.txt", "echo 'line2' >> append.txt", "cat append.txt"]),
    ("redirect_stdin", ["echo 'input for wc' > infile.txt", "wc -w < infile.txt"]),
    #("heredoc_simple", ["cat << EOF\nhello from heredoc\nEOF"]),
    #("heredoc_with_pipe", ["cat << EOF | wc -c\nline1\nline22\nEOF"]),
    #("fail but need heredoc", ["cat << stop | cat > >\nhello\nstop"]),
    # ("complex test", ["ls | cat << stop | ls -la | cat << stop1 | ls | cat << stop2 | ls -la >> out | cat << stop3"]),

    # --- 6. Error Handling & Edge Cases ---
    ("command_not_found", ["a_command_that_does_not_exist"]),
    # ("cd_non_existent_dir", ["cd /non/existent/path/"]),
    ("empty_command", ["", "echo 'after empty line'"]),
    ("command_with_only_spaces", ["   ", "echo 'after spaces'"]),
    ("redirect_no_permission", ["touch perm.txt", "chmod 000 perm.txt", "echo hello > perm.txt"]),

    # --- .Syntax Errors
    ("single_redir_in", [">"]),
    ("cmd not found", [".."]),
    ("Is a directory", ["../"]),
]

# --- Helper Function to Normalize Shell Output ---
# THE FINAL, SIMPLER FIX IS HERE
def _normalize_output(raw_output: str, commands: list[str]) -> str:
    """
    Cleans the raw output for accurate comparison.
    """
    ansi_escape_regex = re.compile(r'\x1B(?:[@-Z\\-_]|\[[0-?]*[ -/]*[@-~])')
    clean_output = ansi_escape_regex.sub('', raw_output)

    result_lines = []
    prompts_to_ignore = ["minishell$", "bash-test-prompt$"]
    commands_set = set(commands)

    for line in clean_output.splitlines():
        stripped_line = line.strip()

        if not stripped_line:
            continue

        is_prompt_line = any(stripped_line.startswith(p) for p in prompts_to_ignore)
        is_command_echo = stripped_line in commands_set
        is_exit_line = (stripped_line == "exit")

        if not is_prompt_line and not is_command_echo and not is_exit_line:
            # DEFINITIVE FIX: Use simple string methods instead of regex.
            # This is more direct and reliable.
            final_line = stripped_line
            if final_line.startswith("bash: "):
                final_line = final_line[6:] # Slice off "bash: "
            elif final_line.startswith("minishell: "):
                final_line = final_line[11:] # Slice off "minishell: "
            final_line = final_line.replace('`', "'")
            result_lines.append(final_line)

    return "\n".join(result_lines)


# --- Helper Function for Minishell Interactive Testing ---
def run_minishell_interactive(exec_path: str, commands: list[str], timeout: int = 5, cwd: Path = None):
    PROMPT = r"minishell\$\s"
    full_output = ""

    try:
        child = pexpect.spawn(exec_path, timeout=timeout, encoding='utf-8', cwd=str(cwd) if cwd else None)
        child.expect(PROMPT)
        full_output += child.before + child.after

        for command in commands:
            child.sendline(command)
            child.expect(PROMPT)
            full_output += child.before + child.after

        child.sendline("exit")
        child.expect(pexpect.EOF)
        full_output += child.before

    except (pexpect.exceptions.TIMEOUT, pexpect.exceptions.EOF) as e:
        pytest.fail(f"Minishell failed: {type(e).__name__}\nCommands:\n{commands}\nOutput:\n{full_output}")

    child.close()
    return (full_output, child.exitstatus)


# --- Helper Function for Bash Interactive Testing ---
def run_bash_interactive(commands: list[str], timeout: int = 5, cwd: Path = None):
    BASH_PROMPT_STR = "bash-test-prompt$"
    BASH_PROMPT_RE = r"bash-test-prompt\$\s"
    full_output = ""

    try:
        child = pexpect.spawn('bash', ['--norc', '--noprofile'], timeout=timeout, encoding='utf-8', cwd=str(cwd) if cwd else None)

        child.sendline(f"PS1='{BASH_PROMPT_STR} '")
        child.expect(BASH_PROMPT_RE)

        child.sendline("")
        child.expect(BASH_PROMPT_RE)

        for command in commands:
            child.sendline(command)
            child.expect(BASH_PROMPT_RE)
            full_output += child.before + child.after

        child.sendline("exit")
        child.expect(pexpect.EOF)
        full_output += child.before

    except (pexpect.exceptions.TIMEOUT, pexpect.exceptions.EOF) as e:
        pytest.fail(f"Bash (reference) failed: {type(e).__name__}\nCommands:\n{commands}\nOutput:\n{full_output}")

    child.close()
    return (full_output, child.exitstatus)


# --- The Main Comparison Test ---
@pytest.mark.parametrize("test_id, commands", INTERACTIVE_TEST_CASES)
def test_interactive_comparison(minishell_exec, tmp_test_dir, test_id, commands):
    m_raw_output, m_exit_code = run_minishell_interactive(
        minishell_exec, commands, cwd=tmp_test_dir
    )

    b_raw_output, b_exit_code = run_bash_interactive(
        commands, cwd=tmp_test_dir
    )

    m_clean_output = _normalize_output(m_raw_output, commands)
    b_clean_output = _normalize_output(b_raw_output, commands)

    assert m_clean_output == b_clean_output, (
        f"Test '{test_id}' failed due to different output.\n\n"
        f"--- MINISHELL CLEANED OUTPUT ---\n{m_clean_output}\n"
        f"--------------------------------\n\n"
        f"--- BASH (EXPECTED) CLEANED ---\n{b_clean_output}\n"
        f"-------------------------------"
    )

    assert m_exit_code == b_exit_code, (
        f"Test '{test_id}' failed due to different final exit codes.\n"
        f"Minishell exited with: {m_exit_code}\n"
        f"Bash exited with: {b_exit_code}"
    )
