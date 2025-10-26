# tests/test_minishell.py
import pexpect
import pytest
from pathlib import Path
import re
import time

# --- Test Case Definitions ---
INTERACTIVE_TEST_CASES = [
    # --- 1. Basic Built-ins and Commands ---
    ("simple_echo", ["echo hello world"]),
    ("echo_with_n_flag", ["echo -n no newline"]),
    ("simple_pwd", ["pwd"]),
    # ("cd_and_pwd", ["mkdir test_dir", "cd test_dir", "pwd"]),
    # ("cd_to_parent", ["mkdir -p a/b", "cd a/b", "cd ..", "pwd"]),
    # ("env_basic", ["env"]),
    ("combined tests", ["touch tmp_x_file1", "tmp_x_file1","echo $?","./tmp_x_file1","echo $?","export PATH=$HOME","echo $PATH","tmp_x_file1","echo $?","./tmp_x_file1","echo $?","unset PATH","tmp_x_file1","echo $?","./tmp_x_file1","echo $?","echo 42","/bin/rm -f tmp_x_file1"]),

    # --- 2. Environment Variables (export, unset) ---
    # ("single_export", ["export"]),
    ("export_and_echo", ["export VAR1=first", "echo $VAR1"]),
    ("export_overwrite", ["export VAR_OW=A", "export VAR_OW=B", "echo $VAR_OW"]),
    ("unset_variable", ["export TEMP_VAR=hello", "unset TEMP_VAR", "echo $TEMP_VAR"]),
    ("unset_PATH", ["unset PATH", "pwd","cd /bin", "ls | wc -l"]),
    # ("export_no_value", ["export NO_VAL", "env | grep NO_VAL"]),
    ("export_multiple", ["export A=1 B=2 C=hello", "echo $A $B $C"]),
    ("unset_multiple", ["export A=1 B=2 C=3", "unset A C", "echo $A$B$C"]),
    ("export_invalid_identifier", ["export 1VAR=fail", "echo $?"]), # $? 应为 1
    ("export_invalid_identifier_2", ["export VAR=test", "export ?VAR=fail", "echo $VAR"]),

    # --- 3. Quotes and Variable Expansion ---
    ("double_quotes_expansion", ['export D_QUOTE="world"', 'echo "hello $D_QUOTE"']),
    ("single_quotes_no_expansion", ['export S_QUOTE="world"', 'echo \'hello $S_QUOTE\'']),
    ("undefined_var", ["echo $THIS_VAR_IS_NOT_SET"]),
    ("exit_status_success", ["/bin/true", "echo $?"]), # $? 应该是 0
    ("exit_status_failure", ["/bin/false", "echo $?"]), # $? 应该是 1
    ("echo space var", ['echo "   $   "']),
    ("echo vars", ['echo "$USER$HOME"']),
    ("echo vars with dollar", ['echo "$USER$HOME$"']),
    # ("expansion_empty_var", ["export EMPTY_VAR=", 'echo "hello${EMPTY_VAR}world"']),
    ("expansion_in_single_quotes_inside_double", ['echo "This is \'$USER\'"']),

    # --- 4. Pipes ---
    ("simple_pipe", ["echo 'abc' | grep b"]),
    ("multiple_pipes", ["echo 'a test b test c other' | grep test | wc -l"]),
    # ("pipe_with_builtin", ["env | sort | head -n 5"]),
    ("pipe_exit_status_true", ["/bin/false | /bin/true", "echo $?"]), # $? 应该是 0 (最后命令)
    ("pipe_exit_status_false", ["/bin/true | /bin/false", "echo $?"]), # $? 应该是 1 (最后命令)

    # --- 5. Redirections ---
    ("redirect_stdout", ["echo 'content' > outfile.txt", "cat outfile.txt"]),
    ("redirect_stdout_append", ["echo 'line1' > append.txt", "echo 'line2' >> append.txt", "cat append.txt"]),
    ("redirect_stdin", ["echo 'input for wc' > infile.txt", "wc -w < infile.txt"]),
    ("heredoc_simple", ["cat << EOF\nhello from heredoc\nEOF"]),
    ("heredoc_with_pipe", ["cat << EOF | wc -c\nline1\nline22\nEOF"]),
    # ("fail but need heredoc", ["cat << stop | cat > >\nhello\nstop"]),
    ("heredoc_no_expansion", ["export A=world", "cat << 'EOF'\nhello $A\nEOF"]),
    ("redir_builtin", ["pwd > pwd_out.txt", "cat pwd_out.txt"]),
    # ("pipe_and_redir_out", ["echo 'a\nb\nc' | grep b > b_out.txt", "cat b_out.txt"]),
    ("multiple_redirs", ["echo 'in' > in.txt", "cat < in.txt > out.txt", "cat out.txt"]),
    ("create_empty_file", ["> empty_file.txt", "ls -l empty_file.txt"]),

    # --- 6. Error Handling & Edge Cases ---
    ("command_not_found", ["a_command_that_does_not_exist", "echo $?"]), # $? 应该是 127
    ("cd_non_existent_dir", ["cd /non/existent/path/", "echo $?"]), # $? 应该是 1
    ("empty_command", ["", "echo 'after empty line'"]),
    ("command_with_only_spaces", ["   ", "echo 'after spaces'"]),
    ("redirect_no_permission", ["touch perm.txt", "chmod 000 perm.txt", "echo hello > perm.txt", "echo $?", "chmod 644 perm.txt"]), # $? 应该是 1
    ("cat_non_existent", ["cat non_existent_file.txt", "echo $?"]), # $? 应该是 1
    # ("ls_no_permission", ["mkdir test_dir_perm", "chmod 000 test_dir_perm", "ls test_dir_perm", "echo $?"]),
    ("is_a_directory", ["./test_dir_perm", "echo $?"]), # $? 应该是 126

    # --- 7. Syntax Errors (Parser Tests) ---
    ("single_redir_in", [">"]),
    ("single_redir_out", ["<"]),
    ("error_redir_in_out", ["> <"]),
    ("cmd not found", [".."]),
    ("Is a directory", ["../"]),
    ("syntax_pipe_start", ["| ls", "echo $?"]), # $? 应为 2 (bash)
    # ("syntax_pipe_end", ["ls |", "echo $?"]),
    ("syntax_double_pipe", ["ls | | grep a", "echo $?"]),
    ("syntax_redir_no_file", ["echo hello >", "echo $?"]),
    ("syntax_double_redir_in", ["< in.txt < in2.txt cat", "echo $?"]),
    ("syntax_pipe_redir_mix", ["echo hello | > outfile", "echo $?"]),

    # --- 8. (新增) 逻辑运算符和子 Shell (我们调试的核心) ---

    # 8.1 顶层逻辑运算符 (测试 executor 和 execute_logical_op)
    ("logical_and_fail", ["true && false", "echo $?"]), # $? 预期: 1
    ("logical_and_short_circuit", ["false && true", "echo $?"]), # $? 预期: 1
    ("logical_or_success", ["false || true", "echo $?"]), # $? 预期: 0
    ("logical_or_short_circuit", ["true || false", "echo $?"]), # $? 预期: 0

    # 8.2 子 Shell ( ... ) 退出码 (测试 execute_group 的 exit() 逻辑)
    ("subshell_simple_fail", ["(false)", "echo $?"]), # $? 预期: 1
    ("subshell_simple_success", ["(true)", "echo $?"]), # $? 预期: 0
    ("subshell_logical_and_fail", ["(true && false)", "echo $?"]), # ⭐️ 关键测试: $? 预期 1
    ("subshell_logical_and_sc", ["(false && true)", "echo $?"]), # ⭐️ 关键测试: $? 预期 1
    ("subshell_logical_or_success", ["(false || true)", "echo $?"]), # ⭐️ 关键测试: $? 预期 0
    ("subshell_no_fork_command", ["(cd .)", "echo $?"]), # 测试不 fork 的 builtin 在 subshell 中的 $? (预期 0)
    ("subshell_nested_fail", ["((true && (false || true)) && false)", "echo $?"]), # $? 预期 1
    ("subshell_nested_success", ["((false && true) || true)", "echo $?"]), # $? 预期 0

    # 8.3 管道和子 Shell 组合 (我们最初的 bug)
    ("pipe_subshell_rhs_fail", ["true | (true && false)", "echo $?"]), # $? 预期 1
    ("pipe_subshell_rhs_success", ["false | (false || true)", "echo $?"]), # $? 预期 0
    ("pipe_subshell_lhs_fail", ["(true && false) | true", "echo $?"]), # $? 预期 0 (管道 $? 看右侧)
    ("pipe_subshell_lhs_fail_2", ["(true && false) | false", "echo $?"]), # $? 预期 1 (管道 $? 看右侧)

    # 8.4 完整复现我们修复的 bug
    ("original_bug_repro_simple", ["echo 1 | (grep 1 && grep 2)", "echo $?"]), # $? 预期 1
    ("original_bug_repro_full", ["(echo 1 && echo 2) | (grep 1 && grep 2)", "echo $?"]), # ⭐️ 最终测试: $? 预期 1
    ("original_bug_variation_or", ["(echo 1 && echo 2) | (grep 1 || grep 2)", "echo $?"]), # $? 预期 0 (RHS subshell 成功)
    ("original_bug_variation_fail_sc", ["(echo 1 && echo 2) | (grep 3 && grep 1)", "echo $?"]), # $? 预期 1 (RHS subshell 失败)

    # 8.5 子 Shell 环境隔离
    ("subshell_redir_and_pipe", ["(echo subshell_output > subshell_file.txt) | wc -c", "cat subshell_file.txt"]), # wc 应为 0, cat 应输出 "subshell_output"
]

SIGNAL_TEST_CASES = [
    # Test Ctrl-C (SIGINT) at an empty prompt
    # We expect it to do nothing but show a new prompt. $? should be set (e.g., to 1 or 130).
    ("signal_ctrl_c_prompt", ["SIGINT_PROMPT", "echo $?"]),

    # Test Ctrl-C (SIGINT) during a running command
    # We expect it to interrupt 'sleep' and set $? to 130.
    # TODO
    #("signal_ctrl_c_sleep", ["sleep 5", "SIGINT_CMD", "echo $?"]),

    # Test Ctrl-\ (SIGQUIT) at an empty prompt
    # Bash ignores this. Minishell should too.
    # TODO
    #("signal_ctrl_quit_prompt", ["SIGQUIT_PROMPT", "echo 'still here'"]),

    # Test Ctrl-\ (SIGQUIT) during a running command
    # We expect it to interrupt 'sleep', print "Quit: 3" (in bash), and set $? to 131.
    # TODO
    #("signal_ctrl_quit_sleep", ["sleep 5", "SIGQUIT_CMD", "echo $?"]),

    # Test Ctrl-C (SIGINT) during a heredoc
    # We expect it to cancel the heredoc and return to the prompt.
    # TODO
    #("signal_ctrl_c_heredoc", ["cat << EOF", "some input", "SIGINT_HEREDOC", "echo 'should run'"]),

    # Test Ctrl-D (EOF) at an empty prompt
    # This should cause the shell to exit.
    ("signal_ctrl_d_empty_prompt", ["SIGEOF_PROMPT"]),
]

# --- Helper Function to Normalize Shell Output ---
# THE FINAL, SIMPLER FIX IS HERE
def _normalize_output(raw_output: str, commands: list[str]) -> str:
    """
    Cleans the raw output for accurate comparison.
    (Fixed version to handle minishell's prefixed output and bash's heredoc echo)
    """
    # Detect if this is a heredoc test
    is_heredoc_test = any("<<" in cmd for cmd in commands)

    # Remove ANSI escape codes
    ansi_escape_regex = re.compile(r'\x1B(?:[@-Z\\-_]|\[[0-?]*[ -/]*[@-~])')
    clean_output = ansi_escape_regex.sub('', raw_output)

    result_lines = []
    prompts_to_ignore = ["minishell$", "bash-test-prompt$"]

    for line in clean_output.splitlines():
        stripped_line = line.strip()

        if not stripped_line:
            continue

        if stripped_line == "exit":
            continue

        is_prompt_line = False
        for p in prompts_to_ignore:
            if stripped_line.startswith(p):
                is_prompt_line = True
                break
        if is_prompt_line:
            continue

        # Handle output followed by a prompt (e.g., "no newlineminishell$...")
        output_part = stripped_line
        prompt_index = -1
        for p in prompts_to_ignore:
            found_index = stripped_line.find(p)
            if found_index != -1 and (prompt_index == -1 or found_index < prompt_index):
                prompt_index = found_index

        if prompt_index != -1:
            output_part = stripped_line[:prompt_index]

        # --- NEW LOGIC [PART 1] ---
        # Strip all leading '>' and spaces from every line.
        # This turns "> > > 13" into "13"
        # And turns "> line1" into "line1"
        final_line = output_part.lstrip('> ').strip()
        # --- END NEW LOGIC ---

        if not final_line:
            continue

        # Clean error messages (same as before)
        if final_line.startswith("bash: "):
            final_line = final_line[6:]
        elif final_line.startswith("minishell: "):
            final_line = final_line[11:]

        final_line = final_line.replace('`', "'")
        result_lines.append(final_line)

    # --- NEW LOGIC [PART 2] ---
    # This is the crucial part.
    # If it was a heredoc test AND we have multiple lines (like bash output)
    # AND we can find the 'EOF' marker...
    if is_heredoc_test and len(result_lines) > 1:
        eof_index = -1
        try:
            # Find the line that is just "EOF"
            eof_index = result_lines.index("EOF")
        except ValueError:
            pass # Not found, maybe it was 'EOF' or something else

        if eof_index != -1 and eof_index + 1 < len(result_lines):
            # If we found "EOF" and there is a line *after* it,
            # then THAT line is the *only* real output we care about.
            return result_lines[eof_index + 1]

        # Fallback for bash (e.g., if EOF was quoted, or output is missing)
        # and for minishell (if it somehow produced multiple lines)
        if len(result_lines) > 0:
             # Just return the last line, which is *probably* the output.
             # This will handle `> hello $A\n> EOF\nhello $A` -> `hello $A`
            return result_lines[-1]

    # If it's not a heredoc test, or it was minishell's single-line output,
    # just join and return everything.
    return "\n".join(result_lines)

# --- Helper Function for Minishell Interactive Testing ---
def run_minishell_interactive(exec_path: str, commands: list[str], timeout: int = 5, cwd: Path = None):
    PROMPT = r"minishell\$\s"
    HEREDOC_PROMPT = r">\s" # The prompt for heredoc input
    full_output = ""

    # --- NEW: State variables ---
    in_heredoc = False
    heredoc_delimiter = ""

    try:
        child = pexpect.spawn(exec_path, timeout=timeout, encoding='utf-8', cwd=str(cwd) if cwd else None)
        child.expect(PROMPT)
        full_output += child.before + child.after

        # --- NEW: Use enumerate for lookahead ---
        for i, command in enumerate(commands):
            # --- 1. Signal Handling Logic ---
            if command == "SIGINT_PROMPT":
                child.sendintr() # Send Ctrl-C (SIGINT)
                child.expect(PROMPT)
                full_output += child.before + child.after
            elif command == "SIGINT_CMD":
                child.sendintr() # Send Ctrl-C to interrupt command
                child.expect(PROMPT)
                full_output += child.before + child.after
            elif command == "SIGINT_HEREDOC":
                child.sendintr() # Send Ctrl-C to interrupt heredoc
                child.expect(PROMPT) # Expect it to cancel and return to main prompt
                full_output += child.before + child.after
                in_heredoc = False # --- FIX: Exit heredoc state ---

            # --- THIS IS THE FIX ---
            elif command == "SIGQUIT_PROMPT":
                child.sendcontrol('\\') # Send Ctrl-\ (SIGQUIT)
                # Bash ignores this signal at the prompt and prints NOTHING.
                # Therefore, we should NOT expect a new prompt.
                # We just send the signal and continue.
                pass
            # --- END OF FIX ---

            elif command == "SIGQUIT_CMD":
                child.sendcontrol('\\') # Send Ctrl-\ to interrupt command
                child.expect(PROMPT) # Expect it to quit and return to main prompt
                full_output += child.before + child.after
            elif command == "SIGEOF_PROMPT":
                child.sendcontrol('d') # Send Ctrl-D (EOF)
                child.expect(pexpect.EOF) # Expect the shell to exit
                full_output += child.before
                break # Shell has exited, stop sending commands

            # --- 2. Rewritten Regular Command Handling ---
            else:
                child.sendline(command)

                # --- FIX: Check if this is the heredoc delimiter ---
                if in_heredoc and command == heredoc_delimiter:
                    in_heredoc = False
                    heredoc_delimiter = ""
                    child.expect(PROMPT) # After delimiter, expect main prompt
                    full_output += child.before + child.after

                # --- FIX: Check if this command STARTS a heredoc ---
                elif "<<" in command:
                    in_heredoc = True
                    # Basic parser: assumes `<< DELIMITER`
                    try:
                        heredoc_delimiter = command.split("<<")[1].strip().split()[0].replace("'", "").replace("\"", "")
                    except IndexError:
                        heredoc_delimiter = "EOF" # Fallback

                    try:
                        index = child.expect([HEREDOC_PROMPT, PROMPT])
                        full_output += child.before + child.after
                        if index == 1: # Syntax error or immediate failure
                            in_heredoc = False
                    except pexpect.exceptions.TIMEOUT:
                        child.expect(PROMPT)
                        full_output += child.before + child.after
                        in_heredoc = False # Failed

                # --- FIX: Check if we are *inside* a heredoc ---
                elif in_heredoc:
                    child.expect(HEREDOC_PROMPT) # Expect *another* heredoc prompt
                    full_output += child.before + child.after

                # --- FIX: Check for blocking command followed by a signal ---
                elif ("sleep" in command) and (i + 1 < len(commands)) and ("_CMD" in commands[i+1]):
                    pass # Do NOT expect. Loop to next command to send signal immediately.

                # --- Default case: Not in heredoc, not a blocking cmd ---
                else:
                    child.expect(PROMPT)
                    full_output += child.before + child.after


        # --- 3. Final Exit ---
        if "SIGEOF_PROMPT" not in commands:
            child.sendline("exit")
            child.expect(pexpect.EOF)
            full_output += child.before

    except (pexpect.exceptions.TIMEOUT, pexpect.exceptions.EOF) as e:
        # --- 4. Modified Exception Handling ---
        if "SIGEOF_PROMPT" in commands and isinstance(e, pexpect.exceptions.EOF):
            pass # This is a successful test
        else:
            pytest.fail(f"Minishell failed: {type(e).__name__}\nCommands:\n{commands}\nOutput:\n{full_output}")

    child.close()
    return (full_output, child.exitstatus)

# --- Helper Function for Bash Interactive Testing ---
def run_bash_interactive(commands: list[str], timeout: int = 5, cwd: Path = None):
    BASH_PROMPT_STR = "bash-test-prompt$"
    BASH_PROMPT_RE = r"bash-test-prompt\$\s"
    HEREDOC_PROMPT = r">\s"
    full_output = ""

    # --- NEW: State variables ---
    in_heredoc = False
    heredoc_delimiter = ""

    try:
        child = pexpect.spawn('bash', ['--norc', '--noprofile'], timeout=timeout, encoding='utf-8', cwd=str(cwd) if cwd else None)

        child.sendline(f"PS1='{BASH_PROMPT_STR} '")
        child.expect(BASH_PROMPT_RE)

        child.sendline("")
        child.expect(BASH_PROMPT_RE)
        full_output = ""

        # --- NEW: Use enumerate for lookahead ---
        for i, command in enumerate(commands):
            # --- 1. Signal Handling Logic (Mirrors minishell) ---
            if command == "SIGINT_PROMPT":
                child.sendintr()
                child.expect(BASH_PROMPT_RE)
                full_output += child.before + child.after
            elif command == "SIGINT_CMD":
                child.sendintr()
                child.expect(BASH_PROMPT_RE)
                full_output += child.before + child.after

            # --- THIS IS THE ROBUST FIX ---
            elif command == "SIGINT_HEREDOC":
                child.sendintr() # 1. Send Ctrl-C to interrupt
                child.expect(BASH_PROMPT_RE) # 2. Wait for the first prompt
                full_output += child.before + child.after
                in_heredoc = False # 3. Reset state

                # 4. Send an empty line to 'flush' the TTY state
                # This ensures bash is *really* ready for the next command
                child.sendline("")
                child.expect(BASH_PROMPT_RE) # 5. Wait for the second prompt
                full_output += child.before + child.after # (We can discard this output, but it's good to log)
            # --- END OF ROBUST FIX ---

            elif command == "SIGQUIT_PROMPT":
                child.sendcontrol('\\')
                # Bash ignores this, so we expect *nothing*.
                pass

            elif command == "SIGQUIT_CMD":
                child.sendcontrol('\\')
                child.expect(BASH_PROMPT_RE)
                full_output += child.before + child.after
            elif command == "SIGEOF_PROMPT":
                child.sendcontrol('d')
                child.expect(pexpect.EOF)
                full_output += child.before
                break

            # --- 2. Rewritten Regular Command Handling ---
            else:
                child.sendline(command)

                # --- FIX: Check if this is the heredoc delimiter ---
                if in_heredoc and command == heredoc_delimiter:
                    in_heredoc = False
                    heredoc_delimiter = ""
                    child.expect(BASH_PROMPT_RE) # After delimiter, expect main prompt
                    full_output += child.before + child.after

                # --- FIX: Check if this command STARTS a heredoc ---
                elif "<<" in command:
                    in_heredoc = True
                    try:
                        heredoc_delimiter = command.split("<<")[1].strip().split()[0].replace("'", "").replace("\"", "")
                    except IndexError:
                        heredoc_delimiter = "EOF" # Fallback

                    try:
                        index = child.expect([HEREDOC_PROMPT, BASH_PROMPT_RE])
                        full_output += child.before + child.after
                        if index == 1:
                            in_heredoc = False
                    except pexpect.exceptions.TIMEOUT:
                        child.expect(BASH_PROMPT_RE)
                        full_output += child.before + child.after
                        in_heredoc = False

                # --- FIX: Check if we are *inside* a heredoc ---
                elif in_heredoc:
                    child.expect(HEREDOC_PROMPT) # Expect *another* heredoc prompt
                    full_output += child.before + child.after

                # --- FIX: Check for blocking command followed by a signal ---
                elif ("sleep" in command) and (i + 1 < len(commands)) and ("_CMD" in commands[i+1]):
                    pass # Do NOT expect.

                # --- Default case: Not in heredoc, not a blocking cmd ---
                else:
                    child.expect(BASH_PROMPT_RE)
                    full_output += child.before + child.after

        # --- 3. Final Exit (Mirrors minishell) ---
        if "SIGEOF_PROMPT" not in commands:
            child.sendline("exit")
            child.expect(pexpect.EOF)
            full_output += child.before

    except (pexpect.exceptions.TIMEOUT, pexpect.exceptions.EOF) as e:
        # --- 4. Modified Exception Handling (Mirrors minishell) ---
        if "SIGEOF_PROMPT" in commands and isinstance(e, pexpect.exceptions.EOF):
            pass # Successful Ctrl-D test
        else:
            pytest.fail(f"Bash (reference) failed: {type(e).__name__}\nCommands:\n{commands}\nOutput:\n{full_output}")

    child.close()
    return (full_output, child.exitstatus)

# Combine your test lists
ALL_TEST_CASES = INTERACTIVE_TEST_CASES + SIGNAL_TEST_CASES

# Update the parametrize decorator
@pytest.mark.parametrize("test_id, commands", ALL_TEST_CASES)
def test_interactive_comparison(minishell_exec, tmp_test_dir, test_id, commands):
    m_raw_output, m_exit_code = run_minishell_interactive(
        minishell_exec, commands, cwd=tmp_test_dir
    )

    b_raw_output, b_exit_code = run_bash_interactive(
        commands, cwd=tmp_test_dir
    )

    m_clean_output = _normalize_output(m_raw_output, commands)
    b_clean_output = _normalize_output(b_raw_output, commands)

    # --- ADD THIS SPECIALIZED CLEANUP ---
    # After _normalize_output, do signal-specific cleanup

    if "signal_ctrl_c" in test_id:
        # Bash outputs "^C" when interrupted at the prompt, minishell might not.
        # We remove it from both to make the comparison fair.
        # The important part is the $? check.
        m_clean_output = m_clean_output.replace("^C", "").strip()
        b_clean_output = b_clean_output.replace("^C", "").strip()

    if "signal_ctrl_quit_sleep" in test_id:
        # Bash outputs "Quit: 3", minishell might just quit.
        # We remove this specific string to compare the subsequent $? (which should be 131).
        m_clean_output = re.sub(r"Quit(:\s*3)?", "", m_clean_output).strip()
        b_clean_output = re.sub(r"Quit(:\s*3)?", "", b_clean_output).strip()

    # --- END OF SPECIALIZED CLEANUP ---

    assert m_clean_output == b_clean_output, (
        f"Test '{test_id}' failed due to different output.\n\n"
        f"--- MINISHELL CLEANED OUTPUT ---\n{m_clean_output}\n"
        f"--------------------------------\n\n"
        f"--- BASH (EXPECTED) CLEANED ---\n{b_clean_output}\n"
        f"-------------------------------"
    )

    # Handle the Ctrl-D exit code check separately
    if test_id == "signal_ctrl_d_empty_prompt":
        # A clean exit via Ctrl-D should result in exit code 0 (or last $?)
        # For simplicity, let's assume bash exits 0 and minishell should match.
        assert m_exit_code == b_exit_code, (
            f"Test '{test_id}' (Ctrl-D) failed final exit code.\n"
            f"Minishell exited with: {m_exit_code}\n"
            f"Bash exited with: {b_exit_code}"
        )
    else:
        assert m_exit_code == b_exit_code, (
            f"Test '{test_id}' failed due to different final exit codes.\n"
            f"Minishell exited with: {m_exit_code}\n"
            f"Bash exited with: {b_exit_code}"
        )
