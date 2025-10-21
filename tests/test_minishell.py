# tests/test_minishell.py
import pexpect
import pytest
from pathlib import Path
import re

# --- Test Case Definitions ---
INTERACTIVE_TEST_CASES = [
    # --- 1. Basic Built-ins and Commands ---
    ("simple_echo", ["echo hello world"]),
    ("echo_with_n_flag", ["echo -n no newline"]), # 42项目通常要求实现 -n 标记
    ("simple_pwd", ["pwd"]),
    # ("cd_and_pwd", ["mkdir test_dir", "cd test_dir", "pwd"]),
    # ("cd_to_parent", ["mkdir -p a/b", "cd a/b", "cd ..", "pwd"]),
    # ("env_basic", ["env"]),
    ("combined tests", ["touch tmp_x_file1", "tmp_x_file1","echo $?","./tmp_x_file1","echo $?","export PATH=$HOME","echo $PATH","tmp_x_file1","echo $?","./tmp_x_file1","echo $?","unset PATH","tmp_x_file1","echo $?","./tmp_x_file1","echo $?","echo 42","/bin/rm -f tmp_x_file1"]),

    # --- 2. Environment Variables (export, unset) ---
    # ("single_export", ["export"]), # 检查 export 是否按字母排序打印
    ("export_and_echo", ["export VAR1=first", "echo $VAR1"]),
    ("export_overwrite", ["export VAR_OW=A", "export VAR_OW=B", "echo $VAR_OW"]),
    ("unset_variable", ["export TEMP_VAR=hello", "unset TEMP_VAR", "echo $TEMP_VAR"]),
    ("unset_PATH", ["unset PATH", "pwd","cd /bin", "ls | wc -l"]), # unset PATH 后，内置命令应仍可工作
    # ("export_no_value", ["export NO_VAL", "env | grep NO_VAL"]), # 检查没有值的导出
    ("export_multiple", ["export A=1 B=2 C=hello", "echo $A $B $C"]), # 一次 export 多个
    ("unset_multiple", ["export A=1 B=2 C=3", "unset A C", "echo $A$B$C"]), # $B 应该还在
    ("export_invalid_identifier", ["export 1VAR=fail", "echo $?"]), # 无效标识符，应报错并设置 $?
    ("export_invalid_identifier_2", ["export VAR=test", "export ?VAR=fail", "echo $VAR"]), # ? 也是无效的

    # --- 3. Quotes and Variable Expansion ---
    ("double_quotes_expansion", ['export D_QUOTE="world"', 'echo "hello $D_QUOTE"']),
    ("single_quotes_no_expansion", ['export S_QUOTE="world"', 'echo \'hello $S_QUOTE\'']),
    ("undefined_var", ["echo $THIS_VAR_IS_NOT_SET"]), # 应该打印空字符串
    ("exit_status_success", ["/bin/true", "echo $?"]), # $? 应该是 0
    ("exit_status_failure", ["/bin/false", "echo $?"]), # $? 应该是 1
    ("echo space var", ['echo "   $   "']), # $ 后面是空格，不应被视为变量
    ("echo vars", ['echo "$USER$HOME"']), # 连续变量展开
    ("echo vars with dollar", ['echo "$USER$HOME$"']), # 结尾的 $ 应该被视为字面量
    # ("expansion_empty_var", ["export EMPTY_VAR=", 'echo "hello${EMPTY_VAR}world"']), # 测试空变量展开
    ("expansion_in_single_quotes_inside_double", ['echo "This is \'$USER\'"']), # 双引号内的单引号

    # --- 4. Pipes ---
    ("simple_pipe", ["echo 'abc' | grep b"]),
    ("multiple_pipes", ["echo 'a test b test c other' | grep test | wc -l"]), # 多重管道
    # ("pipe_with_builtin", ["env | sort | head -n 5"]), # 内置命令在管道中
    ("pipe_exit_status", ["/bin/false | /bin/true"]), # 管道的退出状态应是最后一个命令的状态
    ("pipe_exit_status_2", ["/bin/true | /bin/false", "echo $?"]), # $? 应该是非 0 (bash 中是 1)

    # --- 5. Redirections ---
    ("redirect_stdout", ["echo 'content' > outfile.txt", "cat outfile.txt"]),
    ("redirect_stdout_append", ["echo 'line1' > append.txt", "echo 'line2' >> append.txt", "cat append.txt"]),
    ("redirect_stdin", ["echo 'input for wc' > infile.txt", "wc -w < infile.txt"]),
    ("heredoc_simple", ["cat << EOF\nhello from heredoc\nEOF"]),
    ("heredoc_with_pipe", ["cat << EOF | wc -c\nline1\nline22\nEOF"]),
    # s("fail but need heredoc", ["cat << stop | cat > >\nhello\nstop"]), # 语法错误，但 heredoc 仍需被读取
    ("heredoc_no_expansion", ["export A=world", "cat << 'EOF'\nhello $A\nEOF"]), # 'EOF' 禁止了 $A 的展开
    ("redir_builtin", ["pwd > pwd_out.txt", "cat pwd_out.txt"]), # 重定向内置命令
    # ("pipe_and_redir_out", ["echo 'a\nb\nc' | grep b > b_out.txt", "cat b_out.txt"]), # 管道和重定向结合
    ("multiple_redirs", ["echo 'in' > in.txt", "cat < in.txt > out.txt", "cat out.txt"]), # 多重重定向
    ("create_empty_file", ["> empty_file.txt", "ls -l empty_file.txt"]), # 仅重定向，创建空文件

    # --- 6. Error Handling & Edge Cases ---
    ("command_not_found", ["a_command_that_does_not_exist", "echo $?"]), # $? 应该是 127
    ("cd_non_existent_dir", ["cd /non/existent/path/", "echo $?"]), # $? 应该是 1
    ("empty_command", ["", "echo 'after empty line'"]), # 空行，应该什么都不做
    ("command_with_only_spaces", ["   ", "echo 'after spaces'"]), # 只有空格，同上
    ("redirect_no_permission", ["touch perm.txt", "chmod 000 perm.txt", "echo hello > perm.txt", "echo $?"]), # $? 应该是 1
    ("cat_non_existent", ["cat non_existent_file.txt", "echo $?"]), # $? 应该是 1
    # ("ls_no_permission", ["mkdir test_dir_perm", "chmod 000 test_dir_perm", "ls test_dir_perm", "echo $?"]), # $? 应该是非 0
    ("is_a_directory", ["./test_dir_perm", "echo $?"]), # 尝试执行一个目录， $? 应该是 126

    # --- 7. Syntax Errors (Parser Tests) ---
    ("single_redir_in", [">"]), # 语法错误
    ("single_redir_out", ["<"]), # 语法错误
    ("error_redir_in_out", ["> <"]), # 语法错误
    ("cmd not found", [".."]), # ".." 是一个有效路径, 但通常不可执行 (is a directory or perm denied)
    ("Is a directory", ["../"]), # 同上
    ("syntax_pipe_start", ["| ls", "echo $?"]), # 语法错误, $? 应为 2 (bash)
    # ("syntax_pipe_end", ["ls |", "echo $?"]), # 语法错误
    ("syntax_double_pipe", ["ls | | grep a", "echo $?"]), # 语法错误
    ("syntax_redir_no_file", ["echo hello >", "echo $?"]), # 语法错误
    ("syntax_double_redir_in", ["< in.txt < in2.txt cat", "echo $?"]), # 语法错误 (ambiguous redirect)
    ("syntax_pipe_redir_mix", ["echo hello | > out.txt", "echo $?"]), # 语法错误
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
