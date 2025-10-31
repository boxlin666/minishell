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
    ("cd_and_pwd", ["mkdir test_dir", "cd test_dir", "pwd", "cd ..", "rmdir test_dir"]),
    ("cd_to_parent", ["mkdir -p a/b", "cd a/b", "cd ..", "pwd", "cd ..", "/bin/rm -rf a"]),
    #("exit_with_large_number", ["exit 9223372036854775805", "echo $?"]), # 测试 exit 溢出 (bash 会取模 256)
    #("env_basic", ["env"]), # 取消注释以测试 env

    # --- 2. Environment Variables (export, unset) ---
    #("single_export", ["export"]), # Bash 和 minishell 在无参数时行为不同, 可选
    ("export_and_echo", ["export VAR1=first", "echo $VAR1"]),
    ("export_overwrite", ["export VAR_OW=A", "export VAR_OW=B", "echo $VAR_OW"]),
    ("unset_variable", ["export TEMP_VAR=hello", "unset TEMP_VAR", "echo $TEMP_VAR"]),
    # ("unset_PATH_and_exec", ["export OLD_PATH=$PATH", "unset PATH", "pwd", "ls", "echo $?", "export PATH=$OLD_PATH"]), # ls 应失败 (127), pwd (builtin) 应成功
    #("export_no_value", ["export NO_VAL", "env | grep NO_VAL"]), # Minishell 应输出 NO_VAL=
    ("export_multiple", ["export A=1 B=2 C=hello", "echo $A $B $C"]),
    ("unset_multiple", ["export A=1 B=2 C=3", "unset A C", "echo $A$B$C"]),
    ("export_invalid_identifier", ["export 1VAR=fail", "echo $?"]), # $? 应为 1
    ("export_invalid_identifier_2", ["export VAR=test", "export ?VAR=fail", "echo $VAR"]),
    ("export_with_equals_in_value", ["export NEW=4=2", "env | grep NEW=4=2"]), # 值中包含等号
    ("export_multi_overwrite", ["export T=e E=c S=h L=o L=ok", "echo $L", "$T$E$S$L", "echo $?"]), # L=ok, 'echok' cmd not found (127)
    #("exec_relative_no_path", ["export OLD_PATH=$PATH", "unset PATH", "touch tmp_file", "chmod +x tmp_file", "./tmp_file", "echo $?", "/bin/rm tmp_file", "export PATH=$OLD_PATH"]), # 相对路径执行应成功 (0)

    # --- 3. Quotes and Variable Expansion ---
    ("double_quotes_expansion", ['export D_QUOTE="world"', 'echo "hello $D_QUOTE"']),
    ("single_quotes_no_expansion", ['export S_QUOTE="world"', 'echo \'hello $S_QUOTE\'']),
    ("undefined_var", ["echo $THIS_VAR_IS_NOT_SET"]), # 应输出空行
    ("exit_status_success", ["/bin/true", "echo $?"]), # $? 应该是 0
    ("exit_status_failure", ["/bin/false", "echo $?"]), # $? 应该是 1
    ("echo_space_var", ['echo "   $   "']), # $ 为 ' ' (取决于 shell) 或 '$'
    ("echo_vars", ['echo "$USER$HOME"']),
    ("echo_vars_with_dollar", ['echo "$USER$HOME$"']),
    ("expansion_empty_var", ["export EMPTY_VAR=", 'echo "hello$EMPTY_VARworld"']),
    ("expansion_in_single_quotes_inside_double", ['echo "This is \'$USER\'"']),
    ("echo_empty_double_quotes", ['echo ""']), # 测试空字符串参数
    ("export_concat_vars_and_run", ["export T=e E=c S=h L=o", "$T$E$S$L -nn"]), # $T$E$S$L -> echo
    ("expansion_mixed_quotes_cmd", ["export T=e E=c S=h L=o", '$T$E"C"$L "" -""n', "echo $?"]), # $T$E"C"$L -> ecCo (cmd not found, 127)

    # --- 4. Pipes ---
    ("simple_pipe", ["echo 'abc' | grep b"]),
    ("multiple_pipes", ["echo 'a test b test c other' | grep test | wc -l"]),
    #("pipe_with_builtin", ["env | sort | head -n 5"]),
    ("pipe_exit_status_true", ["/bin/false | /bin/true", "echo $?"]), # $? 应该是 0 (最后命令)
    ("pipe_exit_status_false", ["/bin/true | /bin/false", "echo $?"]), # $? 应该是 1 (最后命令)
    #("pipe_with_early_redir_fail", ["grep 1 < filedoesnotexist | echo 1 | grep 1 | head -1 | cat | ls"]), # grep 失败, 但管道继续

    # --- 5. Redirections (添加了清理) ---
    ("redirect_stdout", ["echo 'content' > outfile.txt", "cat outfile.txt", "/bin/rm outfile.txt"]),
    ("redirect_stdout_append", ["echo 'line1' > append.txt", "echo 'line2' >> append.txt", "cat append.txt", "/bin/rm append.txt"]),
    ("redirect_stdin", ["echo 'input for wc' > infile.txt", "wc -w < infile.txt", "/bin/rm infile.txt"]),
    ("heredoc_simple", ["cat << EOF\nhello from heredoc\nEOF"]),
    ("heredoc_with_pipe", ["cat << EOF | wc -c\nline1\nline22\nEOF"]),
    ("heredoc_no_expansion", ["export A=world", "cat << 'EOF'\nhello $A\nEOF"]),
    ("redir_builtin", ["pwd > pwd_out.txt", "cat pwd_out.txt", "/bin/rm pwd_out.txt"]),
    ("pipe_and_redir_out", ["echo 'abc' | grep b > b_out.txt", "cat b_out.txt", "/bin/rm b_out.txt"]),
    ("multiple_redirs", ["echo 'in' > in.txt", "cat < in.txt > out.txt", "cat out.txt", "/bin/rm in.txt out.txt"]),
    ("create_empty_file", ["> empty_file.txt", "ls -l empty_file.txt", "/bin/rm empty_file.txt"]),
    ("redir_on_pipe_lhs", ["/bin/echo hi > outfile01 | /bin/echo bye", "cat outfile01", "/bin/rm -f outfile01"]), # 'bye' 去 stdout, 'hi' 去文件
    ("redir_to_quoted_filename", ["echo content >'>'", "cat '>'", "/bin/rm -f '>'"]), # 文件名为 '>'
    ("append_to_literal_var_filename", ["echo line1 >> '$USER'", "echo line2 >> '$USER'", "cat '$USER'", "/bin/rm -f '$USER'"]), # 文件名为 '$USER'

    # --- 6. Error Handling & Edge Cases (添加了清理) ---
    ("command_not_found", ["a_command_that_does_not_exist", "echo $?"]), # $? 应该是 127
    ("cd_non_existent_dir", ["cd /non/existent/path/", "echo $?"]), # $? 应该是 1
    ("empty_command", ["", "echo 'after empty line'"]),
    ("command_with_only_spaces", ["   ", "echo 'after spaces'"]),
    ("redirect_no_permission", ["touch perm.txt", "chmod 000 perm.txt", "echo hello > perm.txt", "echo $?", "chmod 644 perm.txt", "/bin/rm perm.txt"]), # $? 应该是 1
    ("cat_non_existent", ["cat non_existent_file.txt", "echo $?"]), # $? 应该是 1
    ("ls_no_permission", ["mkdir test_dir_perm", "chmod 000 test_dir_perm", "ls test_dir_perm", "echo $?", "chmod 755 test_dir_perm", "rmdir test_dir_perm"]),
    ("exec_is_a_directory", ["mkdir test_dir_isadir", "./test_dir_isadir", "echo $?", "rmdir test_dir_isadir"]), # $? 应该是 126
    ("cmd_is_dot_dot", ["..", "echo $?"]), # $? 应该是 127 (command not found)
    ("cmd_is_dot_dot_slash", ["../", "echo $?"]), # $? 应该是 126 (is a directory)
    ("redir_token_as_command", [">> asd", "echo $?"]), # $? 应该是 127 (command not found)
    ("exec_no_permission", ["touch no_exec_file", "chmod 000 no_exec_file", "./no_exec_file", "echo $?", "chmod 644 no_exec_file", "/bin/rm no_exec_file"]), # $? 应该是 126 (Permission denied)

    # --- 7. Syntax Errors (Parser Tests) ---
    ("syntax_lone_redir_out", [">", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_lone_redir_in", ["<", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_redir_in_out_mix", ["> <", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_pipe_start", ["| ls", "echo $?"]), # $? 应为 2 (bash)
    #("syntax_pipe_end", ["ls |", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_double_pipe", ["ls | | grep a", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_redir_no_file", ["echo hello >", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_double_redir_in", ["< in.txt < in2.txt cat", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_pipe_redir_mix", ["echo hello | > outfile", "echo $?", "/bin/rm -f outfile"]), # $? 应为 2 (bash)
    ("syntax_heredoc_pipe", ["<<| echo wtf", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_append_pipe", [">>| echo wtf", "echo $?"]), # $? 应为 2 (bash)
    ("syntax_multiple_empty_pipes", ["| | | | test", "echo $?"]), # $? 应为 2 (bash)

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

    # 8.5 子 Shell 环境隔离 (添加清理)
    ("subshell_redir_and_pipe", ["(echo subshell_output > subshell_file.txt) | wc -c", "cat subshell_file.txt", "/bin/rm subshell_file.txt"]), # wc 应为 0 (subshell stdout 被重定向), cat 应输出 "subshell_output"
]

SIGNAL_TEST_CASES = [
    # Test Ctrl-C (SIGINT) at an empty prompt
    ("signal_ctrl_c_prompt", ["SIGINT_PROMPT", "echo $?"]),

    # Test Ctrl-C (SIGINT) during a running command
    #("signal_ctrl_c_sleep", ["sleep 5", "SIGINT_CMD", "echo $?"]),

    # Test Ctrl-\ (SIGQUIT) at an empty prompt
    #("signal_ctrl_quit_prompt", ["SIGQUIT_PROMPT", "echo 'still here'"]),

    # Test Ctrl-\ (SIGQUIT) during a running command
    #("signal_ctrl_quit_sleep", ["sleep 5", "SIGQUIT_CMD", "echo $?"]),

    # Test Ctrl-C (SIGINT) during a heredoc
    #("signal_ctrl_c_heredoc", ["cat << EOF", "some input", "SIGINT_HEREDOC", "echo 'should run'"]),

    # Test Ctrl-D (EOF) at an empty prompt
    #("signal_ctrl_d_empty_prompt", ["SIGEOF_PROMPT"]),
]

# --- Helper Function to Normalize Shell Output ---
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
    if is_heredoc_test and len(result_lines) > 1:
        # --- 健壮性修改 ---
        # 我们不再硬编码 "EOF"，而是动态地在命令列表中找到分隔符
        # (注意：这仍然是一个简化，它假设测试用例中只有一个 heredoc)
        delimiter_to_find = "EOF" # 默认值
        for cmd in commands:
            if "<<" in cmd:
                try:
                    part_after = cmd.split("<<", 1)[1]
                    delimiter_word = re.split(r'[\s|<>]+', part_after.lstrip())[0]
                    delimiter_to_find = delimiter_word.replace("'", "").replace("\"", "")
                    break # 找到第一个 heredoc 就行
                except (IndexError, AttributeError):
                    pass # 使用默认的 "EOF"

        eof_index = -1
        try:
            # Find the line that is just the delimiter
            eof_index = result_lines.index(delimiter_to_find)
        except ValueError:
            pass # Not found

        if eof_index != -1 and eof_index + 1 < len(result_lines):
            # If we found the delimiter and there is a line *after* it,
            # then THAT line is the *only* real output we care about.
            return result_lines[eof_index + 1]

        if len(result_lines) > 0:
             # Fallback
            return result_lines[-1]

    return "\n".join(result_lines)

# --- Helper Function for Minishell Interactive Testing ---
def run_minishell_interactive(exec_path: str, commands: list[str], timeout: int = 5, cwd: Path = None):
    PROMPT = r"minishell\$\s"
    HEREDOC_PROMPT = r">\s" # The prompt for heredoc input
    full_output = ""

    in_heredoc = False
    heredoc_delimiter = ""

    try:
        child = pexpect.spawn(exec_path, timeout=timeout, encoding='utf-8', cwd=str(cwd) if cwd else None)
        child.expect(PROMPT)
        full_output += child.before + child.after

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

            # --- (已修改) 与 bash 保持一致的健壮性修复 ---
            elif command == "SIGINT_HEREDOC":
                child.sendintr() # 1. Send Ctrl-C to interrupt heredoc
                child.expect(PROMPT) # 2. Expect it to cancel and return to main prompt
                full_output += child.before + child.after
                in_heredoc = False # 3. Exit heredoc state

                # 4. (新增) Flush the TTY state
                child.sendline("")
                child.expect(PROMPT) # 5. Wait for the second prompt
                full_output += child.before + child.after

            elif command == "SIGQUIT_PROMPT":
                child.sendcontrol('\\') # Send Ctrl-\ (SIGQUIT)
                pass # Expect no change, no new prompt

            elif command == "SIGQUIT_CMD":
                child.sendcontrol('\\') # Send Ctrl-\ to interrupt command
                child.expect(PROMPT) # Expect it to quit and return to main prompt
                full_output += child.before + child.after
            elif command == "SIGEOF_PROMPT":
                child.sendcontrol('d') # Send Ctrl-D (EOF)
                child.expect(pexpect.EOF) # Expect the shell to exit
                full_output += child.before
                break # Shell has exited, stop sending commands

            # --- 2. Regular Command Handling ---
            else:
                child.sendline(command)

                if in_heredoc and command == heredoc_delimiter:
                    in_heredoc = False
                    heredoc_delimiter = ""
                    child.expect(PROMPT) # After delimiter, expect main prompt
                    full_output += child.before + child.after

                # --- (已修改) 使用更健壮的解析器 ---
                elif "<<" in command:
                    in_heredoc = True
                    try:
                        # 1. Get everything after '<<'
                        part_after = command.split("<<", 1)[1]
                        # 2. Find the delimiter word
                        delimiter_word = re.split(r'[\s|<>]+', part_after.lstrip())[0]
                        # 3. Remove quotes
                        heredoc_delimiter = delimiter_word.replace("'", "").replace("\"", "")

                        if not heredoc_delimiter: # Handle "cat <<"
                             heredoc_delimiter = "EOF" # Fallback

                    except (IndexError, AttributeError):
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

                elif in_heredoc:
                    child.expect(HEREDOC_PROMPT) # Expect *another* heredoc prompt
                    full_output += child.before + child.after

                elif ("sleep" in command) and (i + 1 < len(commands)) and ("_CMD" in commands[i+1]):
                    pass # Do NOT expect. Loop to next command to send signal immediately.

                else:
                    child.expect(PROMPT)
                    full_output += child.before + child.after

        # --- 3. Final Exit ---
        if "SIGEOF_PROMPT" not in commands:
            child.sendline("exit")
            child.expect(pexpect.EOF)
            full_output += child.before

    except (pexpect.exceptions.TIMEOUT, pexpect.exceptions.EOF) as e:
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

    in_heredoc = False
    heredoc_delimiter = ""

    try:
        child = pexpect.spawn('bash', ['--norc', '--noprofile'], timeout=timeout, encoding='utf-8', cwd=str(cwd) if cwd else None)

        child.sendline(f"PS1='{BASH_PROMPT_STR} '")
        child.expect(BASH_PROMPT_RE)

        child.sendline("")
        child.expect(BASH_PROMPT_RE)
        full_output = ""

        for i, command in enumerate(commands):
            # --- 1. Signal Handling Logic ---
            if command == "SIGINT_PROMPT":
                child.sendintr()
                child.expect(BASH_PROMPT_RE)
                full_output += child.before + child.after
            elif command == "SIGINT_CMD":
                child.sendintr()
                child.expect(BASH_PROMPT_RE)
                full_output += child.before + child.after
            elif command == "SIGINT_HEREDOC":
                child.sendintr() # 1. Send Ctrl-C to interrupt
                child.expect(BASH_PROMPT_RE) # 2. Wait for the first prompt
                full_output += child.before + child.after
                in_heredoc = False # 3. Reset state

                # 4. Send an empty line to 'flush' the TTY state
                child.sendline("")
                child.expect(BASH_PROMPT_RE) # 5. Wait for the second prompt
                full_output += child.before + child.after

            elif command == "SIGQUIT_PROMPT":
                child.sendcontrol('\\')
                pass # Bash ignores this

            elif command == "SIGQUIT_CMD":
                child.sendcontrol('\\')
                child.expect(BASH_PROMPT_RE)
                full_output += child.before + child.after
            elif command == "SIGEOF_PROMPT":
                child.sendcontrol('d')
                child.expect(pexpect.EOF)
                full_output += child.before
                break

            # --- 2. Regular Command Handling ---
            else:
                child.sendline(command)

                if in_heredoc and command == heredoc_delimiter:
                    in_heredoc = False
                    heredoc_delimiter = ""
                    child.expect(BASH_PROMPT_RE) # After delimiter, expect main prompt
                    full_output += child.before + child.after

                # --- (已修改) 使用更健壮的解析器 ---
                elif "<<" in command:
                    in_heredoc = True
                    try:
                        # 1. Get everything after '<<'
                        part_after = command.split("<<", 1)[1]
                        # 2. Find the delimiter word
                        delimiter_word = re.split(r'[\s|<>]+', part_after.lstrip())[0]
                        # 3. Remove quotes
                        heredoc_delimiter = delimiter_word.replace("'", "").replace("\"", "")

                        if not heredoc_delimiter: # Handle "cat <<"
                             heredoc_delimiter = "EOF" # Fallback

                    except (IndexError, AttributeError):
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

                elif in_heredoc:
                    child.expect(HEREDOC_PROMPT) # Expect *another* heredoc prompt
                    full_output += child.before + child.after

                elif ("sleep" in command) and (i + 1 < len(commands)) and ("_CMD" in commands[i+1]):
                    pass # Do NOT expect.

                else:
                    child.expect(BASH_PROMPT_RE)
                    full_output += child.before + child.after

        # --- 3. Final Exit ---
        if "SIGEOF_PROMPT" not in commands:
            child.sendline("exit")
            child.expect(pexpect.EOF)
            full_output += child.before

    except (pexpect.exceptions.TIMEOUT, pexpect.exceptions.EOF) as e:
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

    # --- Specialized Cleanup ---
    if "signal_ctrl_c" in test_id:
        # Bash outputs "^C" when interrupted at the prompt, minishell might not.
        m_clean_output = m_clean_output.replace("^C", "").strip()
        b_clean_output = b_clean_output.replace("^C", "").strip()

    if "signal_ctrl_quit_sleep" in test_id:
        # Bash outputs "Quit: 3", minishell might just quit.
        m_clean_output = re.sub(r"Quit(:\s*3)?", "", m_clean_output).strip()
        b_clean_output = re.sub(r"Quit(:\s*3)?", "", b_clean_output).strip()

    if "signal_ctrl_quit_prompt" in test_id:
        # Bash does nothing, minishell might do nothing.
        # We just want to ensure the final output (e.g. "still here") matches.
        pass

    assert m_clean_output == b_clean_output, (
        f"Test '{test_id}' failed due to different output.\n\n"
        f"--- MINISHELL CLEANED OUTPUT ---\n{m_clean_output}\n"
        f"--------------------------------\n\n"
        f"--- BASH (EXPECTED) CLEANED ---\n{b_clean_output}\n"
        f"-------------------------------"
    )

    if test_id == "signal_ctrl_d_empty_prompt":
        assert m_exit_code == b_exit_code, (
            f"Test '{test_id}' (Ctrl-D) failed final exit code.\n"
            f"Minishell exited with: {m_exit_code}\n"
            f"Bash exited with: {b_exit_code}"
        )
    else:
        # For all other tests, we compare the exit code of the *spawned process*
        # (which is 0 if it exited cleanly via 'exit')
        # This isn't comparing $?, but rather if the shell itself crashed.
        # The $? checks are handled by the normalized output comparison.
        assert m_exit_code == b_exit_code, (
            f"Test '{test_id}' failed due to different final exit codes.\n"
            f"Minishell exited with: {m_exit_code}\n"
            f"Bash exited with: {b_exit_code}"
        )
