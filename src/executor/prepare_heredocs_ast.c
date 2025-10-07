/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_heredocs_ast.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:44:31 by helin             #+#    #+#             */
/*   Updated: 2025/10/07 22:50:14 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <readline/readline.h>

/**
 * @brief Handles a single here-document redirection.
 *
 * This function creates a pipe. It then enters a loop, reading lines from
 * standard input using readline() until the delimiter is encountered. Each line
 * is written to the write-end of the pipe. Finally, the write-end is closed,
 * and the read-end file descriptor is stored in the redirection struct.
 *
 * @param redir The redirection structure for the heredoc.
 * @param shell_data The main shell data structure (not used here but good practice).
 * @return 0 on success, -1 on failure (e.g., pipe creation failed).
 */
static int handle_single_heredoc(t_redir *redir, t_shell_data *shell_data)
{
    int     pipe_fds[2];
    char    *line;
    char    *trimmed_line; // For comparing GNL's output

    if (pipe(pipe_fds) == -1)
    {
        perror("pipe");
        return (-1);
    }
    while (1)
    {
        // 1. 根据模式选择读取函数
        if (shell_data->is_interactive)
            line = readline("> ");
        else
            line = get_next_line(STDIN_FILENO); // 非交互模式使用 GNL

        // 2. 统一处理 EOF
        if (!line)
        {
            // (可选) 在此打印 bash 风格的 EOF 警告
            // fprintf(stderr, "minishell: warning: here-document ... by end-of-file\n");
            break;
        }

        // 3. 统一比较逻辑
        // 因为 get_next_line 会保留换行符，而 readline 不会，
        // 我们需要先去除换行符再进行比较。
        trimmed_line = ft_strtrim(line, "\n");
        if (ft_strncmp(trimmed_line, redir->filename, ft_strlen(redir->filename)) == 0
            && ft_strlen(trimmed_line) == ft_strlen(redir->filename))
        {
            free(trimmed_line);
            free(line);
            break; // 找到分隔符，退出循环
        }
        free(trimmed_line);

        // 4. 统一写入逻辑
        // 将原始的 line 写入管道。对于 GNL 的情况，这会自带换行符。
        write(pipe_fds[1], line, ft_strlen(line));
        // 对于 readline 的情况，我们需要手动补上换行符。
        if (shell_data->is_interactive)
            write(pipe_fds[1], "\n", 1);
        free(line);
    }
    close(pipe_fds[1]);
    redir->heredoc_fd = pipe_fds[0];
    return (0);
}

/**
 * @brief Iterates through all redirections of a simple command and processes heredocs.
 * * @param cmd The simple command node whose redirections are to be processed.
 * @param shell_data The main shell data structure.
 * @return 0 on success, non-zero on failure.
 */
static int process_cmd_heredocs(t_simple_cmd *cmd, t_shell_data *shell_data)
{
    t_list  *current_redir_node;
    t_redir *redir;

    if (!cmd || !cmd->redirs)
        return (0); // Nothing to do.

    current_redir_node = cmd->redirs;
    while (current_redir_node)
    {
        redir = (t_redir *)current_redir_node->content;

        // If the redirection is a heredoc, handle it.
        if (redir->type == REDIR_HEREDOC)
        {
            // The heredoc_fd is initialized to -1. If it's still -1, we process it.
            // This prevents re-processing if the function were ever called multiple times.
            if (redir->heredoc_fd == -1)
            {
                if (handle_single_heredoc(redir, shell_data) != 0)
                    return (1); // An error occurred. Propagate it up.
            }
        }
        current_redir_node = current_redir_node->next;
    }
    return (0); // SUCCESS
}


/**
 * @brief Traverses the AST pre-order to handle all heredocs sequentially.
 * @param node The current node in the AST.
 * @param shell_data The main shell data structure.
 * @return 0 on success, non-zero on interruption or error.
 */
int prepare_heredocs_ast(t_ast_node *node, t_shell_data *shell_data)
{
    if (!node)
        return (0); // SUCCESS

    // Pre-order traversal: process the node first, then its children.
    // This is crucial for heredocs to be processed in the order they appear.

    // If it's a command, process its heredocs.
    if (node->type == NODE_CMD)
    {
        if (process_cmd_heredocs(node->data.cmd_node, shell_data) != 0)
            return (1); // ERROR
    }
    else if (node->type == NODE_PIPE || node->type == NODE_AND || node->type == NODE_OR)
    {
        // Recurse on the left child. If it fails, stop immediately.
        if (prepare_heredocs_ast(node->data.binary_op.left, shell_data) != 0)
            return (1);

        // Recurse on the right child.
        if (prepare_heredocs_ast(node->data.binary_op.right, shell_data) != 0)
            return (1);
    }
    return (0); // SUCCESS
}
