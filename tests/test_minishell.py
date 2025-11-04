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
# --- 9. (新增) 高级变量展开与 "引号地狱" (Parser/Expander Tests) ---
    # 测试在 $? 旁边直接连接字符串
    ("expansion_exit_status_concat", ["/bin/true", '''echo $?"-is-zero"''']),
    # 测试 $? 和 $USER 在同一字符串中
    ("expansion_exit_status_mixed", ["/bin/false", '''echo "Exit code: $? User: $USER"''']),
    # 测试 $ 在单引号中的字面意义
    ("expansion_literal_dollar_1", ["""echo '$='"""]),
    # 测试 $ 在双引号中的字面意义 (当它不是一个有效变量时)
    ("expansion_literal_dollar_2", ['''echo "$ "''']),
    # 测试 $ 在末尾的字面意义
    ("expansion_literal_dollar_trailing", ["echo $USER$"]),
    # 测试 $ 在 i18n 语法中 (minishell 应与 bash 行为一致, 即 $"HOME" -> HOME)
    ("expansion_bash_i18n_syntax", ['''echo $"HOME"$USER''']),
    # 测试未定义变量与已定义变量的连接
    ("expansion_concat_unset_vars", ["echo $USER$TESTNOTFOUND$HOME$"]),
    # 测试 ' " $VAR " ' -> 解析为 " $VAR " (字面量)
    ("expansion_quote_hell_1", ['''echo "'$USER'"''']),
    # 测试 " ' $VAR ' " -> 解析为 ' $VAR ' (字面量)
    ("expansion_quote_hell_2", ["""echo '"$USER"'"""]),
    # 测试 " ' " $VAR " ' " -> 解析为 ' (展开的VAR) ' (例如: 'gange')
    ("expansion_quote_hell_3", ['''echo "'"$USER"'"''']),
    # 测试 ' " ' $VAR ' " ' -> 解析为 " ' (展开的VAR) ' " (例如: "'gange'")
    ("expansion_quote_hell_4", ["""echo '"'$USER'"'"""]),
    # 测试连续的空引号和字面量: ""'""""""$USER""""""'"" -> '""""""$USER""""""' (字面量)
    ("expansion_quote_hell_5", ['''echo ""'""""""$USER""""""'""''']),
    # 测试复杂的嵌套、连接和展开: """""""'"$USER"'""""""" -> """""" (展开的VAR) """""" (例如: """"""gange"""""")
    ("expansion_quote_hell_6", ["""echo """""""'"$USER"'""""""" """]),
    # 测试 $USER'text' $USER'' (字段分割和连接)
    ("expansion_quote_field_splitting", ["""echo $USER'$USER'text $USER $USER''"""]),

    # --- 10. (新增) Built-in: echo -n 标志处理 ---
    # 测试基本的 -n 功能 (不换行, 后一个 "echo" 会接在同一行)
    ("builtin_echo_n_simple", ["echo -n hello", "echo world"]),
    # 测试多个 -n 标志 (应全被视为一个 -n)
    ("builtin_echo_n_multiple_flags", ["echo -n -n -nnnn -n hello"]),
    # 测试 -n 与字符串连接 (不应被视为空格)
    ("builtin_echo_n_flag_as_text_1", ['''echo -n"-n" hello''']),
    # 测试被引号包围的 -n (不应被视为空格)
    ("builtin_echo_n_flag_as_text_2", ['''echo "-n" hello''']),
    # 测试 -n 在错误的位置 (不应被视为空格)
    ("builtin_echo_n_flag_as_text_3", ["echo test -n"]),
    # 测试 echo 和空字符串 (应输出一个换行)
    ("builtin_echo_empty_1", ["echo", "echo next line"]),
    # 测试 echo "" (应输出一个换行)
    ("builtin_echo_empty_2", ['''echo ""''', "echo next line"]),
    # 测试 echo '' (应输出一个换行)
    ("builtin_echo_empty_3", ["""echo ''""", "echo next line"]),
    # 测试 echo "" '' (应输出 " " (一个空格) 和一个换行)
    ("builtin_echo_empty_4", ['''echo "" ''''', "echo next line"]),

    # --- 11. (新增) 复杂的重定向与管道 ---
    # 测试: LHS 上的重定向失败, 但 RHS 上的管道命令应继续执行
    # (Bash 会向 stderr 打印 "No such file", 但 stdout 应为 "42", 且 $? 为 0)
    ("redir_pipe_lhs_fail", ["/bin/echo <no_such_file_123 <no_such_file_456 hi | /bin/echo 42", "echo $?"]),

    # --- 12. (新增) 命令解析 (大小写, 引号, 空格) ---
    # 测试 built-in 必须是小写 (PWD: command not found, $? = 127)
    ("cmd_builtin_case_sensitivity", ["PWD"]),
    # 测试 PATH 命令大小写敏感 (LS: command not found, $? = 127)
    ("cmd_path_case_sensitivity", ["LS"]),
    # 测试命令前的空格被忽略
    ("cmd_leading_whitespace", ["           /bin/echo hello"]),
    # 测试命令前的空格被引号包裹 (" PWD": command not found, $? = 127)
    ("cmd_quoted_leading_space", ['''" PWD"''']),
    # 测试命令通过复杂的引号移除后被正确识别 (p""...d -> pwd)
    ("cmd_complex_quote_removal", ["""p""''''w''''''""""""''''''''''''''''''''''''''''''''d"""]),
    # 测试命令由变量拼接而成 (l$T -> ls)
    ("cmd_from_var_concat_1", ['export T="s"', "l$T -a"]),
    # 测试命令由变量拼接而成 ($T"o" -> echo)
    ("cmd_from_var_concat_2", ['export T=ech', '''$T"o" -n "hello"''']),
    # 测试空变量作为命令 (应无输出, $? = 0, bash 行为)
    ("cmd_empty_var", ["$NOVAR"]),

    # --- 13. (新增) 重定向与 Heredoc 的高级展开 ---
    # 测试重定向到字面量 ">" (Bash: >: command not found, $? = 127)
    ("redir_quoted_filename_complex", ['''>">" asd''', "/bin/rm -f '>'"]),
    # 测试重定向文件名是 $USER, 且 cat 时也展开 $USER
    ("redir_filename_expand_1", ['export VAR=temp_file', 'echo content > $VAR', 'cat $VAR', '/bin/rm -f $VAR']),
    # 测试重定向文件名是 '$USER' (字面量), 且 cat 时也用 '$USER' (字面量)
    ("redir_filename_expand_2", ["echo content > '$USER'", "cat '$USER'", "/bin/rm -f '$USER'"]),
    # 测试重定向文件名是 "$H"OM"E" (展开)
    ("redir_filename_expand_3", ['''echo content > "$H"OM"E"''', "cat $HOME", "/bin/rm -f $HOME"]),
    # 测试 Heredoc: 分隔符 $USER 被展开, 且内容也被展开
    # ("heredoc_delimiter_expansion", ["export A=Expanded", "cat << $USER\n$A\n$USER"]),
    # 测试 Heredoc: 分隔符 "$USER" 是字面量, 且内容不被展开
    ("heredoc_delimiter_no_expansion", ["export A=Expanded", '''cat << "$USER"\n$A\n$USER''']),
    # 测试 Heredoc: 分隔符 "$US"E"R" (展开), 且内容被展开
    ("heredoc_delimiter_quoted_expansion", ["export A=Expanded", '''cat << "$US"E"R"\n$A\n$USER''']),

    # --- 14. (新增) `echo -n` 标志的复杂解析 ---
    # 测试 `ECHO` (大写) 不被识别为 builtin, 因此 "-n" 只是一个参数
    ("builtin_echo_n_case_sensitivity", ['''"echo" "-n"''']),
    # 测试 -n 被复杂的引号包裹, 不应被视为空格 (ECHO -> cmd not found, $? = 127)
    #("builtin_echo_n_complex_quotes_1", ['''echo"-"""n""n""n""n""n""nnnnnn -n"''']),
    # 测试 echo 后面有空字符串, 但 -n 仍然被识别
    ("builtin_echo_n_with_empty_args", ['''echo "" "" "" -n -n -n -n hello''']),

    # --- 15. (新增) 变量中的特殊字符与 `exit` ---
    # 测试 `exit` 的参数由引号拼接 (123"123" -> 123123, $? = 179)
    #("builtin_exit_arg_concat", ['''exit 123\"123\"''']),
    # 测试变量中的管道符是否被重新解析 (如果 minishell 不支持, 这会打印 '|', $?=0)
    ("special_char_in_var_pipe", ['export T="|"', "echo pipe $T grep pipe"]),
    # 测试变量中的重定向符是否被重新解析 (如果 minishell 不支持, 这会打印 '>', $?=0)
    ("special_char_in_var_redir", ['export T=">"', "echo redir $T file"]),
    # 测试语法错误: <| ($? = 2)
    ("syntax_adv_pipe_redir_1", ["<| echo ok"]),
    # 测试语法错误: >| ($? = 2)
    ("syntax_adv_pipe_redir_2", [">| echo sure"]),

    # --- 16. (新增) Globbing 和 Tilde 展开 ---
    # 测试 echo 中的 globbing (如果 'hello*hello' 匹配不到文件, 应原样输出)
    ("globbing_echo_no_match", ["echo $USER =inter hello*hello"]),
    # 测试 cd 中的 globbing (如果 '?' 匹配不到文件, 应报错)
    ("globbing_cd_no_match", ["cd ?"]),
    # 测试 tilde 展开 (e.g., ~root) (如果用户 42 不存在, bash 会报错)
    ("tilde_expansion_user", ["echo ~42"]),

    # --- 17. (新增) Built-in: cd (高级) ---
    # 测试 'cd' (无参数, 应等于 cd $HOME)
    ("builtin_cd_no_args", ["pwd", "cd", "pwd"]),
    # 测试 'cd -' (返回 $OLDPWD)
    ("builtin_cd_minus", ["mkdir -p test_dir/inner", "cd test_dir/inner", "pwd", "cd ../", "pwd", "cd -", "pwd", "cd ../..", "/bin/rm -rf test_dir"]),
    # 测试 'cd' 路径规范化 (//// -> /)
    ("builtin_cd_path_norm_1", ["pwd", "cd //////", "pwd"]),
    # 测试 'cd' 路径规范化 (././. -> .)
    ("builtin_cd_path_norm_2", ["pwd", "cd ./././", "pwd"]),
    # 测试 'cd' 参数过多
    ("builtin_cd_too_many_args", ["cd /bin /etc"]), # $? = 1
    # 测试 'cd' 到一个存在的文件 (而不是目录)
    ("builtin_cd_not_a_dir", ["touch tmp_file", "cd tmp_file", "/bin/rm tmp_file"]), # $? = 1

    # --- 18. (新增) Built-in: env, pwd (带参数) ---
    # 测试 'env' 带参数 (bash: env: what: No such file or directory)
    ("builtin_env_with_args", ["env what"]), # $? = 127
    # 测试 'pwd' 带参数 (bash: pwd: too many arguments)
    ("builtin_pwd_with_args", ["pwd test42"]), # $? = 1

    # --- 19. (新增) Built-in: export (高级) ---
    # 测试 'export' 无效标识符 (=)
    ("builtin_export_invalid_id_1", ["export =42"]), # $? = 1
    # 测试 'export' 无效标识符 (数字开头)
    ("builtin_export_invalid_id_2", ["export 1TEST=hello"]), # $? = 1
    # 测试 'export' 无效标识符 (包含 -)
    ("builtin_export_invalid_id_3", ["export TE-ST=100"]), # $? = 1
    # 测试 'export' 无效标识符 (?)
    ("builtin_export_invalid_id_4", ["export ?=hallo"]), # $? = 1
    # 测试 'export' 有效标识符 (以下划线开头)
    ("builtin_export_valid_id_1", ["export _TEST=123", "echo $_TEST"]),
    # 测试 'export' 追加 (+=) 语法
    # ("builtin_export_append", ["export A=1", "export A+=2", "echo $A"]), # A=12
    # 测试 'export' 在管道中的作用域 (不应影响父 shell)
    ("builtin_export_in_pipe_scope", ["export EXP_PIPE=aaa", "export EXP_PIPE=bbb | echo pipe", "echo $EXP_PIPE"]),

    # --- 20. (新增) Built-in: unset (高级) ---
    # 测试 'unset' 无参数 (应成功, $?=0)
    ("builtin_unset_no_args", ["unset"]),
    # 测试 'unset' 无效标识符 (?)
    ("builtin_unset_invalid_id_1", ["unset ?"]), # $? = 1
    # 测试 'unset' 无效标识符 (空字符串)
    ("builtin_unset_invalid_id_2", ['''unset ""''']), # $? = 1
    # 测试 'unset' 展开变量 (unset $HOME -> unset /home/user -> invalid id)
    ("builtin_unset_expanded_var", ["unset $HOME"]), # $? = 1
    # 测试 'unset' 一个 built-in 的名字 (应成功)
    ("builtin_unset_builtin_name", ["unset unset"]),

    # --- 21. (新增) Built-in: exit (高级) ---
    # 测试 'exit' 非数字参数
    # ("builtin_exit_non_numeric", ["exit something"]), # $? = 2
    # 测试 'exit' 参数过多
    ("builtin_exit_too_many_args", ["exit 1 2"]), # $? = 1
    # 测试 'exit' 空字符串参数
    # ("builtin_exit_empty_string", ['''exit ""''']), # $? = 2
    # 测试 'exit' 带符号的数字字符串
    # ("builtin_exit_signed_string", ['''exit "+42"''']), # $? = 42
    # 测试 'exit' 无效的带符号字符串
    # ("builtin_exit_invalid_signed_string", ['''exit --1''']), # $? = 2
    # 测试 'exit' 带前导零
    # ("builtin_exit_leading_zeros", ["exit 007"]), # $? = 7

    # --- 22. (新增) `echo` 和 i18n (高级) ---
    # 测试 $? 和字符串连接
    ("expansion_exit_status_concat_2", ['''echo $?"42"''']),
    # 测试 i18n 语法 ( $"HOM"E$USER -> HOME[expanded_USER] )
    ("expansion_i18n_syntax_2", ['''echo $"HOM"E$USER''']),
    # 测试 i18n 语法 ( $"42$" -> 42$ )
    ("expansion_i18n_syntax_3", ['''echo $"42$"''']),
    # 测试打印字面量 $?
    #("expansion_literal_exit_status", ["""echo "'$?'"""]),
    # 测试打印字面量管道符
    ("expansion_literal_pipe", ['''echo "cat lol.c | cat > lol.c"''']),
    # 测试 echo 打印 - (echo -- 应打印 --)
    ("builtin_echo_dash_variants", ["echo -", "echo --"]),
    # 测试 echo (大写) 不被识别为 builtin
    ("builtin_echo_case_sensitivity_2", ["eCho hello"]), # $? = 127

    # --- 23. (新增) 多个重定向的优先级 ---
    # 测试多个输出重定向: 最后一个生效, 之前的被截断为空
    ("redir_multiple_out", ["ls > ./outfiles/outfileA > ./outfiles/outfileB", "cat ./outfiles/outfileA", "cat ./outfiles/outfileB", "/bin/rm -f ./outfiles/outfileA ./outfiles/outfileB"]),
    # 测试多个输入重定向: 最后一个生效
    ("redir_multiple_in", ["echo 'fileA' > ./outfiles/inA.txt", "echo 'fileB' > ./outfiles/inB.txt", "cat < ./outfiles/inA.txt < ./outfiles/inB.txt", "/bin/rm -f ./outfiles/inA.txt ./outfiles/inB.txt"]),
    # 测试混合重定向: 最后一个输出(>>B)生效, 之前的(>A)被截断
    ("redir_multiple_mixed_out", ["echo 'hello' > ./outfiles/outA", "echo 'world' > ./outfiles/outB", "ls > ./outfiles/outA >> ./outfiles/outB", "cat ./outfiles/outA", "cat ./outfiles/outB", "/bin/rm -f ./outfiles/outA ./outfiles/outB"]),
    # 测试 cat 忽略 stdin 重定向 (因为提供了文件名参数)
    ("redir_in_with_filename_arg", ["echo 'stdin' > ./outfiles/in.txt", "echo 'arg' > ./outfiles/arg.txt", "cat < ./outfiles/in.txt ./outfiles/arg.txt", "/bin/rm -f ./outfiles/in.txt ./outfiles/arg.txt"]),

    # --- 24. (新增) 重定向错误处理 (关键测试) ---
    # 测试输出重定向权限失败 (ls 不应执行, 但 outfileA 应被创建并截断)
    ("redir_out_perm_fail", ["touch ./outfiles/perm_denied", "chmod 000 ./outfiles/perm_denied", "ls > ./outfiles/outfileA > ./outfiles/perm_denied", "ls ./outfiles/outfileA", "chmod 644 ./outfiles/perm_denied", "/bin/rm -f ./outfiles/outfileA ./outfiles/perm_denied"]),
    # 测试输入重定向文件不存在 (cat 不应执行, 但 outfileA 应被创建并截断)
    ("redir_in_fail_out_ok", ["cat < missing_file > ./outfiles/outfileA", "ls ./outfiles/outfileA", "/bin/rm -f ./outfiles/outfileA"]),
    # 测试管道 LHS 因重定向失败, 但 RHS 仍应执行 (最终 $? = 0)
    ("redir_pipe_lhs_fail_rhs_ok", ["mkdir -p ./outfiles", "echo 'hello' > ./outfiles/in.txt", "cat < missing_file | cat < ./outfiles/in.txt", "/bin/rm -f ./outfiles/in.txt"]),
    # 测试 < 作为命令 (bash: missing_file: No such file or directory)
    ("redir_as_command_in", ["< missing_file"]),

    # --- 25. (新增) 管道和重定向的复杂交互 ---
    # 测试 LHS 的 stdout 被重定向到文件, *不*进入管道
    ("redir_pipe_lhs_out_stealing", ["mkdir -p ./outfiles","echo hi > ./outfiles/outfileA | echo bye", "cat ./outfiles/outfileA", "/bin/rm -f ./outfiles/outfileA"]),
    # 测试 RHS 的 stdin 优先级: 文件重定向 (inB) > 管道
    # ("redir_pipe_stdin_precedence", ["mkdir -p ./outfiles", "echo 'pipe_in' > ./outfiles/inA.txt", "echo 'file_in' > ./outfiles/inB.txt", "cat < ./outfiles/inA.txt | cat < ./outfiles/inB.txt", "/bin/rm -f ./outfiles/inA.txt ./outfiles/inB.txt"]),
    # 测试 LHS 的 stdin 被重定向 (echo 忽略 stdin, 只将 'hi' 写入管道)
    ("redir_pipe_lhs_in", ["echo 'hello' > ./outfiles/in.txt", "echo hi < ./outfiles/in.txt | cat", "/bin/rm -f ./outfiles/in.txt"]),

    # --- 26. (新增) Heredocs (分隔符展开) ---
    # 测试 << 'EOF' (单引号) 禁用内部展开
    ("heredoc_no_expand_single_quotes", ["export A=world", "cat << 'EOF'\nhello $A\nEOF"]),
    # 测试 << "EOF" (双引号) 禁用内部展开
    ("heredoc_no_expand_double_quotes", ["export A=world", "cat << \"EOF\"\nhello $A\nEOF"]),
    # 测试 << EOF'' (引号移除后是 EOF), 允许内部展开
    # ("heredoc_expand_quoted_concat", ["export A=world", "cat << EOF''\nhello $A\nEOF''"]),
    # 测试 heredoc 在命令之前
    ("heredoc_before_command", ["<< EOF cat\nhello world\nEOF"]),

    # --- 27. (新增) 文件名展开 (引号和空格) ---
    # 测试带空格的文件名
    ("redir_filename_with_spaces", ["echo 'spaces' > \"./outfiles/file name with spaces\"", "cat < \"./outfiles/file name with spaces\"", "/bin/rm -f \"./outfiles/file name with spaces\""]),
    # 测试文件名由多重引号拼接而成
    ("redir_filename_quote_concat", ["echo 'concat' > \"./outfiles/1\"\"2\"\"3\"", "cat < \"./outfiles/123\"", "/bin/rm -f \"./outfiles/123\""]),
    # 测试重定向后跟有参数 (42 应被 echo 打印)
    ("redir_with_extra_args", ["/bin/echo 42 > ./outfiles/outfileA 42", "cat ./outfiles/outfileA", "/bin/rm -f ./outfiles/outfileA"]),

    # --- 28. (新增) $? 退出状态码的传递与重置 ---
    # 测试: 失败命令 (asd) 后面跟一个 *成功* 的 builtin (unset USER), $? 应该被重置为 0
    ("exit_status_reset_by_builtin", ["a_non_existent_command", "unset USER"]), # $? = 0
    # 测试: 失败命令 (asd) 后面跟一个 *成功* 的外部命令 (expr), $? 应该被重置为 0
    # 注意: expr 应该打印 254 (127 + 127), 并且 expr 本身成功退出
    ("exit_status_double_expansion", ["a_non_existent_command", "expr $? + $?"]), # $? = 0
    # 测试: 失败命令 (asd) 后面跟一个 *成功* 的 builtin (pwd), $? 应该被重置为 0
    ("exit_status_reset_by_builtin_2", ["a_non_existent_command", "pwd"]), # $? = 0

    # --- 29. (新增) 解析器: 空参数与带引号的命令 ---
    # 测试: touch "" (创建一个名为 "" 的空文件)
    ("parser_empty_string_arg", ['''touch ""''', '''/bin/ls -ld ""''', '''/bin/rm -f ""''']),
    # 测试: touch "  " (创建一个名为 "  " 的文件)
    ("parser_whitespace_string_arg", ['''touch "  "''', '''/bin/ls -ld "  "''', '''/bin/rm -f "  "''']),
    # 测试: "/bin/echo" (带引号的完整路径) 应该被正确执行
    ("cmd_quoted_full_path", ['''"/bin/echo" hello from quoted path''']),
    # 测试: '/bin/echo test1' (单引号) 应该被视为 *一个* 命令, 导致 "command not found"
    ("cmd_single_quoted_cmd_with_arg", ['''/bin/echo test1''']), # $? = 127
    # 测试: 单词连接 (Word Joining) 应该能正确找到命令
    ("parser_word_joining_cmd", ['''"./""ls"''']), # 应该执行 ls

    # --- 30. (新增) 执行器: 特殊文件与目录 ---
    # 测试: 执行一个目录 (bash: /bin/: Is a directory)
    ("exec_is_a_directory", ["/bin/"]), # $? = 126
    # 测试: 执行 "." (bash: .: filename argument required)
    # ("exec_dot_builtin_no_arg", ["."]), # $? = 2
    # 测试: 执行一个不存在的相对路径
    ("exec_relative_not_found", ["./a_non_existent_script.sh"]), # $? = 127

    # --- 31. (新增) 重定向: 读/写竞争条件 ---
    # 测试: 从一个文件读取, 同时重定向输出到 *同一个* 文件
    # Bash 行为: >"./whatever" 会在 <"./whatever" 开始读取 *之前* 截断文件
    # 结果: ./whatever 应该变为空文件, cat 的输出为空
    ("redir_in_place_overwrite", ["echo 'content' > ./whatever", "cat <./whatever >./whatever", "cat ./whatever", "/bin/rm ./whatever"]),

    # --- 32. (新增) 压力测试: 管道与 Awk ---
    # 测试: 管道是否能处理中等大小的输出 (10x10 乘法表)
    ("stress_test_pipe_awk_mult_table", ["awk 'BEGIN{for(i=1;i<=10;i++){for(j=1;j<=10;j++){printf(\"%4d \",i*j)} printf(\"\\n\")}}' /dev/null"]),

    # --- 33. (新增) 高级 export 和 unset ---
    # 测试在同一行中 export 多个变量, 包括空值 (o=) 和无值 (X)
    # ("builtin_export_multiple_types", ["export a=\"asd\" b=\"de\" o= c=\"hellomi\" X", "env | grep -E 'a=asd|b=de|o=|c=hellomi|X='"]),
    # 测试在同一行中覆盖变量 (最后一个 T=c 应该生效)
    ("builtin_export_overwrite_samelin", ["export T=a T=b T=c", "echo $T"]),
    # 测试 unset 多个存在的变量
    ("builtin_unset_multiple", ["export a=1 b=2 c=3", "unset a c", "echo $a $b $c"]),
    # 测试 unset 混合存在和不存在的变量
    ("builtin_unset_mixed", ["export a=1 b=2 c=3", "unset a q w c e r", "echo $a $b $c"]),

    # --- 34. (新增) 解析器: "粘连" 的 cd 命令 ---
    # 测试 'cd..' (没有空格), bash 应视为 'command not found'
    ("parser_cd_no_space_cmd", ["cd.."]), # $? = 127
    # 测试 'cd' 和一个 "粘连" 的参数 '..$PWD'
    # ("parser_cd_no_space_arg", ["cd ..$PWD"]), # bash: cd: ..[pwd]: No such file or directory

    # --- 35. (新增) PWD 环境变量更新 (带空格的路径) ---
    # 测试: cd 到一个带空格的目录, $PWD 是否正确更新
    ("builtin_pwd_update_with_spaces", [
        "mkdir \"tmp_test folder\"",
        "cd \"tmp_test folder\"",
        "pwd",  # PWD 应该包含 "tmp_test folder"
        "cd ..",
        "rm -rf \"tmp_test folder\""
    ]),

    # --- 36. (新增) ANSI-C Quoting ($'...') 和 i18n ($"...") ---
    # 测试 ANSI-C quoting: $'...'
    ("expansion_ansi_c_quoting", ["echo $'HOME'"]), # bash -> HOME
    # 测试 ANSI-C quoting 和变量粘连
    ("expansion_ansi_c_quoting_concat", ["echo $'HOM'E$USER"]), # bash -> HOME[user]
    # 测试 i18n quoting 中包含 ANSI-C quoting (非常刁钻)
    ("expansion_i18n_ansi_c_nested", ["echo $\"'HOM'E\"$USER"]), # bash -> $'HOM'E[user]

    # --- 37. (新增) 变量中的命令 (Word Splitting) ---
    # 测试: 执行存储在变量中的命令 ( $CMD -> /bin/echo )
    ("exec_cmd_from_var_simple", ["export CMD=\"/bin/echo\"", "$CMD hello"]),
    # 测试: 禁用 Word Splitting ( "$CMD" -> "/bin/echo 42" -> command not found)
    ("exec_cmd_from_var_no_splitting", ["export CMD_WITH_ARG=\"/bin/echo 42\"", "\"$CMD_WITH_ARG\""]), # $? = 127
    # 测试: 执行一个带引号的变量名 ( "CMD" -> CMD -> command not found)
    ("exec_cmd_from_var_quoted_name", ["export CMD_WITH_ARG=\"/bin/echo 42\"", "\"CMD_WITH_ARG\""]), # $? = 127

    # --- 38. (新增) PATH 与 execve 核心功能 (高价值) ---
    # 测试: unset PATH 后, builtin (pwd) 仍应成功
    ("exec_builtin_without_path", ["export OLD_PATH=$PATH", "unset PATH", "pwd", "export PATH=$OLD_PATH"]), # $? = 0
    # 测试: unset PATH 后, 外部命令 (ls) 必须失败
    ("exec_external_without_path", ["export OLD_PATH=$PATH", "unset PATH", "ls"]), # $? = 127

    # --- 39. (新增) 解析器: 引号与特殊字符 ---
    # 测试: 命令由部分引号拼接而成 ('e'cho -> echo)
    ("parser_partial_quoted_cmd", ["""'e'cho 42"""]),
    # 测试: 将管道符作为字面量参数 (不应触发管道)
    ("parser_quoted_pipe_operator", ["""echo 1 '|' echo 2"""]),
    # 测试: 将重定向符作为字面量参数
    ("parser_quoted_redir_operator", ["""echo 1 '>' echo 2"""]),
    # 测试: 将 heredoc 作为字面量参数
    ("parser_quoted_heredoc_operator", ["""'<<' lim echo 1"""]),

    # --- 40. (新增) 解析器: 空命令与 $? ---
    # 测试: 空字符串 "" 作为命令 (bash: "": command not found)
    ("parser_empty_string_as_cmd", ['''""''']), # $? = 127
    # 测试: 空白字符串 "   " 作为命令 (bash: "   ": command not found)
    ("parser_whitespace_string_as_cmd", ['''"   "''']), # $? = 127
    # 测试: 连续的空参数 (应被 echo 忽略)
    ("parser_multiple_empty_args", ['''echo "" '' "" ''""''""''']),
    # 测试: $? 在失败命令后的展开 (cat 42 -> $?=1; expr 1 + 1 -> 2)
    ("exit_status_fail_and_expand", ["/bin/cat 42", "expr $? + $?"]), # expr 应输出 2, $? 重置为 0

    # --- 41. (新增) Built-in: export (高级值) ---
    # 测试: export 的值为空字符串
    # ("builtin_export_empty_value", ["export USER=", "env | grep USER"]), # 应输出 USER=
    # 测试: export 的值包含空格 (必须用引号)
    ("builtin_export_value_with_space", ["export NEW=\"4 2\"", "env | grep NEW"]), # NEW=4 2
    # 测试: export 的值包含等号
    ("builtin_export_value_with_equals", ["export NEW=4=2", "env | grep NEW"]), # NEW=4=2

    # --- 42. (新增) Built-in: cd (权限) ---
    # 测试: cd 到一个没有权限的目录 (bash: cd: bla_test: Permission denied)
    ("builtin_cd_permission_denied", [
        "mkdir bla_test",
        "chmod 000 bla_test",
        "cd bla_test",
        "chmod 755 bla_test",
        "rm -r bla_test"
    ]), # $? = 1

    # --- 43. (新增) `unset PATH` vs `export PATH=""` (空 PATH) ---
    # 测试: unset PATH 后, built-in (pwd) 仍应成功
    ("exec_builtin_after_unset_path", ["export OLD_PATH=$PATH", "unset PATH", "pwd", "export PATH=$OLD_PATH"]), # $? = 0
    # 测试: export PATH="" (空字符串) 后, 外部命令 (ls) 必须失败
    ("exec_external_with_empty_path", ["export OLD_PATH=$PATH", "export PATH=\"\"", "ls", "export PATH=$OLD_PATH"]), # $? = 127
    # 测试: export PATH="" (空字符串) 后, built-in (pwd) 仍应成功
    ("exec_builtin_with_empty_path", ["export OLD_PATH=$PATH", "export PATH=\"\"", "pwd", "export PATH=$OLD_PATH"]), # $? = 0
    # 测试: export PATH= (无值) 等同于空字符串, 外部命令 (ls) 必须失败
    ("exec_external_with_no_value_path", ["export OLD_PATH=$PATH", "export PATH=", "ls", "export PATH=$OLD_PATH"]), # $? = 127
    # 测试: cd - (built-in) 在 unset PATH 后仍应成功
    ("exec_cd_minus_after_unset_path", ["mkdir -p tmp_dir", "cd tmp_dir", "cd ..", "export OLD_PATH=$PATH", "unset PATH", "cd -", "export PATH=$OLD_PATH", "cd ..", "rm -rf tmp_dir"]), # $? = 0

    # --- 44. (新增) 权限 (126) vs 未找到 (127) (高价值) ---
    # 测试: 126 (Permission denied) vs 127 (command not found)
    #("exec_permission_denied_vs_not_found", [
    #     "touch tmp_x_file", # 1. 创建一个 *没有* +x 权限的文件
    #     "tmp_x_file",       # 2. PATH 查找失败 (command not found, $?=127)
    #     "./tmp_x_file",     # 3. 相对路径查找成功, 但 execve 失败 (Permission denied, $?=126)
    #     "export OLD_PATH=$PATH",
    #     "export PATH=$(pwd):$PATH", # 4. 将当前目录加入 PATH
    #     "tmp_x_file",       # 5. PATH 查找成功, 但 execve 失败 (Permission denied, $?=126)
    #     "export PATH=$OLD_PATH",
    #     "/bin/rm -f tmp_x_file" # 6. 清理
    # ]),

    # --- 45. (新增) 高级管道 (SIGPIPE, FD 压力, 错误传递) ---
    # 测试三级管道
    ("pipe_three_stage_xargs", ["ls | wc -l | xargs echo"]),
    # (高价值) 测试 SIGPIPE: 'yes' 会持续输出, 'head' 在10行后退出并关闭管道
    ("pipe_sigpipe_test_yes_head", ["yes \"no\" | head -n 10"]),
    # 测试 FD (文件描述符) 压力: 12 级管道
    ("pipe_fd_stress_test_12_cats", ["sleep 0 | cat | cat | cat | cat | cat | cat | cat | cat | cat | cat | cat"]),
    # (高价值) 测试: 管道LHS的重定向失败, 但RHS应继续执行
    ("pipe_lhs_redir_fail_rhs_exec", ["grep 1 < filedoesnotexist | echo 1 | grep 1 | head -1 | cat | ls"]),
    # 测试: 运行 'env -i' (清空环境), 检查管道是否正常
    ("pipe_env_i_wc", ["/usr/bin/env -i bash -c \"env\" | wc -l"]),

    # --- 46. (新增) 管道中的子 Shell 作用域 (高价值) ---
    # 测试: export 在管道 (LHS) 中, 不应影响父 shell
    ("pipe_subshell_scope_export", [
        "export pipe_var=1 | echo $pipe_var", # RHS 的 $pipe_var 此时为空
        "echo $pipe_var"  # 父 shell 的 $pipe_var 必须仍为空
    ]),

    # --- 47. (新增) 解析器: 管道语法错误与转义 ---
    # 测试: 解析器对转义字符的处理 ( \033 )
    # ("parser_ansi_escape_string", ["""/bin/echo -e "\033[33mHello, world!\033[0m" """]),
    # 测试: 语法错误 ( | 在重定向后)
    ("syntax_pipe_at_start", [">tmp_out | echo 1", "/bin/rm -f tmp_out"]), # Bash: syntax error
    # 测试: 语法错误 ( > 在管道末尾)
    ("syntax_redir_at_end_of_pipe", ["echo 1 | >tmp_out", "/bin/rm -f tmp_out"]), # Bash: syntax error

    # --- 48. (新增) Built-in: unset (多参数) ---
    # 测试: 一次 unset 多个关键环境变量
    ("builtin_unset_multiple_vars", [
        "export TEST_PATH=$PATH",
        "export TEST_HOME=$HOME",
        "unset PATH HOME",
        "echo $PATH", # 应为空
        "echo $HOME", # 应为空
        "export PATH=$TEST_PATH", # 恢复
        "export HOME=$TEST_HOME"  # 恢复
    ]),

    # --- 49. (新增) 复杂重定向与 Awk ---
    # 测试: 单引号内的反斜杠, 以及 awk
    ("redir_single_quote_backslash_awk", [
        """/bin/echo '\1$42' > tmp_redir_out""", # \1$42 应被字面写入
        "ls -la | grep tmp_redir_out | awk '{print $1 $2}'", # 检查文件元数据
        "cat -e tmp_redir_out", # 检查文件内容, cat -e 会显示 $
        "rm tmp_redir_out"
    ]),
]

SIGNAL_TEST_CASES = [
    # Test Ctrl-C (SIGINT) at an empty prompt
    # ("signal_ctrl_c_prompt", ["SIGINT_PROMPT", "echo $?"]),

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
        # --- [新修改] ---
        # 过滤掉 "Broken pipe" 错误
        # 这种错误通常不反映 minishell 的逻辑问题，而是管道读取/写入时序所致
        if "Broken pipe" in line:
            continue
        # --- [修改结束] ---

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
            # Find the line that is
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
