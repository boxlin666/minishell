/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_heredocs_ast.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:44:31 by helin             #+#    #+#             */
/*   Updated: 2025/10/23 20:39:37 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>
#include "executor.h"
#include "lexer.h"
#include "signals.h"
#include <termios.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <readline/readline.h>

/**
 * @brief (无需修改) 恢复子进程的终端属性
 */
void restore_terminal_for_child(void)
{
    struct termios  term_attrs;

    if (tcgetattr(STDIN_FILENO, &term_attrs) == -1)
    {
        perror("tcgetattr");
        return;
    }
    term_attrs.c_lflag |= ISIG;
    term_attrs.c_lflag &= ~ECHOCTL;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &term_attrs) == -1)
        perror("tcsetattr");
}

/**
 * @brief (Debug 修正版) Heredoc 循环, 增加了调试打印
 *
 * @param pipe_write_fd 管道的写端
 * @param redir         Heredoc 重定向结构
 * @param shell_data    用于变量展开
 */
void    run_heredoc_loop(int pipe_write_fd, t_redir *redir, t_shell_data *shell_data)
{
    char    *line;
    char    *content_to_write;

    // --- 调试语句 (1) ---
    // 打印 '---' 是为了让你看清楚 delimiter 左右是否有隐藏的空格或换行符
    fprintf(stderr, "\n[HEREDOC DEBUG] Delimiter is: '---%s---'\n", redir->filename);
    fprintf(stderr, "[HEREDOC DEBUG] to_expand is: %d\n", redir->to_expand);
    // ---------------------

    while (1)
    {
        line = readline("> ");
        if (!line) // EOF (Ctrl+D)
        {
            fprintf(stderr, "[HEREDOC DEBUG] EOF (Ctrl+D) received.\n");
            break ;
        }

        // --- 调试语句 (2) ---
        fprintf(stderr, "[HEREDOC DEBUG] Line read: '---%s---'\n", line);
        // ---------------------

        // 检查 delimiter
        if (ft_strcmp(line, redir->filename) == 0)
        {
            fprintf(stderr, "[HEREDOC DEBUG] Delimiter matched. Exiting loop.\n");
            free(line);
            break ;
        }

        // 展开变量 (如果需要)
        if (redir->to_expand)
            content_to_write = expander(line, -1, shell_data);
        else
            content_to_write = ft_strdup(line);

        // 释放 readline 读取的原始行
        free(line);

        // 将处理后的内容写入管道, 并 *加上换行符*
        if (content_to_write)
        {
            write(pipe_write_fd, content_to_write, ft_strlen(content_to_write));
            free(content_to_write);
        }
        write(pipe_write_fd, "\n", 1);
    }

    fprintf(stderr, "[HEREDOC DEBUG] Loop finished. Closing pipe and exiting child.\n");
    // 子进程完成任务, 关闭管道并退出
    close(pipe_write_fd);
    exit(0);
}
/**
 * @brief (修正版) 处理单个 heredoc, 修复了 fd 保存的 bug
 *
 * @param redir The redirection structure for the heredoc.
 * @param shell_data The main shell data structure.
 * @return 0 on success, -1 on failure (Ctrl+C or system error).
 */
static int  handle_single_heredoc(t_redir *redir, t_shell_data *shell_data)
{
    int     pipe_fds[2];
    pid_t   pid;
    int     status;

    if (pipe(pipe_fds) == -1)
        return (perror("pipe"), -1);

    setup_signal_wait_heredoc(); // 父进程: 准备等待
    pid = fork();
    if (pid == -1)
    {
        close(pipe_fds[0]);
        close(pipe_fds[1]);
        return (perror("fork"), -1);
    }
    if (pid == 0)
    {
        // --- 子进程 (Heredoc) ---
        restore_terminal_for_child(); // 恢复终端
        setup_signal_heredoc();       // 子进程: 设置 SIGINT (exit)
        close(pipe_fds[0]);           // 子进程不需要读
        run_heredoc_loop(pipe_fds[1], redir, shell_data);
        exit(0); // 正常退出 (run_heredoc_loop 内部已 exit, 此处为保险)
    }

    // --- 父进程 ---
    close(pipe_fds[1]); // 父进程不需要写
    waitpid(pid, &status, 0);
    setup_signal_interactive(); // 恢复父进程的交互式信号

    // 检查子进程是否被 SIGINT (Ctrl+C) 中断
    if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
    {
        write(1, "\n", 1);     // 模拟 bash 换行
        close(pipe_fds[0]);    // 关闭管道读端, 因为它没用
        return (-1);           // 返回错误, 停止后续命令执行
    }

    // 检查子进程是否正常退出
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
    {
        // ⭐️ 关键 Bug 修复 ⭐️
        // 保存管道的读端, 以便 executor 使用
        redir->heredoc_fd = pipe_fds[0];
        return (0); // 成功
    }

    // 其他未知错误 (例如 GNL 失败或子进程崩溃)
    close(pipe_fds[0]);
    return (-1);
}

/**
 * @brief (新函数) 遍历一个 *节点* 上的重定向列表, 处理所有 heredocs
 *
 * 替换了旧的 process_cmd_heredocs
 *
 * @param node 要处理的 AST 节点 (NODE_CMD 或 NODE_GROUP)
 * @param shell_data The main shell data structure.
 * @return 0 on success, non-zero on failure.
 */
static int  process_node_heredocs(t_ast_node *node, t_shell_data *shell_data)
{
    t_list  *current_redir_node;
    t_redir *redir;

    if (!node || !node->redirs) // 节点为空或没有重定向
        return (0);

    current_redir_node = node->redirs;
    while (current_redir_node)
    {
        redir = (t_redir *)current_redir_node->content;
        if (redir->type == REDIR_HEREDOC)
        {
            // 假设 t_redir.heredoc_fd 默认初始化为 -1
            if (redir->heredoc_fd == -1)
            {
                if (handle_single_heredoc(redir, shell_data) != 0)
                    return (1); // 用户按了 Ctrl+C 或发生错误
            }
        }
        current_redir_node = current_redir_node->next;
    }
    return (0); // SUCCESS
}

/**
 * @brief (修正版) 遍历 AST (pre-order) 以处理所有 heredocs
 *
 * @param node The current node in the AST.
 * @param shell_data The main shell data structure.
 * @return 0 on success, 1 on interruption or error.
 */
int prepare_heredocs_ast(t_ast_node *node, t_shell_data *shell_data)
{
    if (!node)
        return (0);

    // Pre-order (先序遍历): 必须先处理当前节点, 再处理子节点
    // 这样 heredoc 按从左到右的顺序执行

    // 1. (修正) 处理 *当前节点* 的 heredocs
    //    适用于 NODE_CMD 和 NODE_GROUP
    if (process_node_heredocs(node, shell_data) != 0)
        return (1); // Ctrl+C 或 error

    // 2. (修正) 递归子节点
    if (node->type == NODE_PIPE || node->type == NODE_AND
        || node->type == NODE_OR)
    {
        if (prepare_heredocs_ast(node->data.binary_op.left, shell_data) != 0)
            return (1);
        if (prepare_heredocs_ast(node->data.binary_op.right, shell_data) != 0)
            return (1);
    }
    else if (node->type == NODE_GROUP)
    {
        // (修正) 必须递归进入 GROUP 的子 AST
        if (prepare_heredocs_ast(node->data.group_node, shell_data) != 0)
            return (1);
    }
    // (NODE_CMD 没有子节点, 自动停止)

    return (0); // SUCCESS
}
