/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:37:56 by helin             #+#    #+#             */
/*   Updated: 2025/09/29 14:35:19 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"

/**
 * @brief The core recursive function that walks the AST and executes nodes.
 * @param node The current AST node to execute.
 * @param shell_data The main shell data structure.
 * @param pid_list The list to accumulate child PIDs.
 * @return The exit status of the executed node.
 */
int execute_node(t_ast_node *node, t_shell_data *shell_data, t_list **pid_list)
{
    int status;
    int pipe_fd[2];
    pid_t pid1, pid2;

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    status = 0;
    if (!node)
        return (status);
    
    if (node->type == NODE_CMD)
        return (execute_simple_command(node->data.cmd_node, shell_data, pid_list));
    else if (node->type == NODE_PIPE)
    {
        xpipe(pipe_fd);
        pid1 = xfork();
        if (pid1 == 0)
        {
            signal(SIGINT, SIG_DFL);
            signal(SIGQUIT, SIG_DFL);
            xclose(pipe_fd[0]);
            xdup2(pipe_fd[1], STDOUT_FILENO);
            xclose(pipe_fd[1]);
            exit(executor(node->data.binary_op.left, shell_data));
        }
        pid2 = xfork();
        if (pid2 == 0) // Right child of pipe
        {
            signal(SIGINT, SIG_DFL);
            signal(SIGQUIT, SIG_DFL);
            xclose(pipe_fd[1]);
            xdup2(pipe_fd[0], STDIN_FILENO);
            xclose(pipe_fd[0]);
            exit(executor(node->data.binary_op.right, shell_data));
        }
        xclose(pipe_fd[0]);
        xclose(pipe_fd[1]);
        ft_lstadd_back(pid_list, ft_lstnew((void *)(long)pid1));
        ft_lstadd_back(pid_list, ft_lstnew((void *)(long)pid2));
    }
    else if (node->type == NODE_AND)
    {
        status = executor(node->data.binary_op.left, shell_data);
        // Wait for the left part to finish before deciding on the right part.
        // status = wait_for_children(*pid_list); // You need a function to wait for a specific PID group
        if (status == 0)
            status = executor(node->data.binary_op.right, shell_data);
    }
    else if (node->type == NODE_OR)
    {
        status = executor(node->data.binary_op.left, shell_data);
        // status = wait_for_children(*pid_list);
        if (status != 0)
            status = executor(node->data.binary_op.right, shell_data);
    }
    return (status);
}
