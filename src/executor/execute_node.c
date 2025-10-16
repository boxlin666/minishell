/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:37:56 by helin             #+#    #+#             */
/*   Updated: 2025/10/16 16:57:43 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"

/**
 * @brief The core recursive function that walks the AST and executes nodes.
 * @param node The current AST node to execute.
 * @param shell_data The main shell data structure.
 * @param pid_list The list to accumulate child PIDs for the current execution scope.
 * @return The exit status of the executed node.
 */
int execute_node(t_ast_node *node, t_shell_data *shell_data, t_list **pid_list)
{
    int status;

    status = 0;
    if (!node)
        return (status);
    // For simple commands, execute and add PID to the list.
    if (node->type == NODE_CMD)
        return (execute_simple_command(node->data.cmd_node, shell_data, pid_list));
    // For pipes, the logic is complex. The fork-twice model is one way.
    else if (node->type == NODE_PIPE)
    {
        // For pipes, we launch two children concurrently. The parent shell will
        // wait for them later. The exit status of a pipe is the status of its
        // rightmost command, which is handled by wait_for_children.
        int pipe_fd[2];
        pid_t pid1, pid2;

        xpipe(pipe_fd);
        pid1 = xfork();
        if (pid1 == 0)
        {
            t_list *child_pids = NULL;
            int exit_status;
            setup_signal_child();
            xclose(pipe_fd[0]);
            xdup2(pipe_fd[1], STDOUT_FILENO);
            xclose(pipe_fd[1]);
            exit_status = execute_node(node->data.binary_op.left, shell_data, &child_pids);
            // If the left side is not a simple command, it might have its own children.
            // We must wait for them before this pipe process exits.
            if (ft_lstsize(child_pids) > 0)
                exit_status = wait_for_children(child_pids);
            ft_lstclear(&child_pids, NULL);
            exit(exit_status);
        }
        pid2 = xfork();
        if (pid2 == 0)
        {
            t_list *child_pids = NULL;
            int exit_status;
            setup_signal_child();
            xclose(pipe_fd[1]);
            xdup2(pipe_fd[0], STDIN_FILENO);
            xclose(pipe_fd[0]);
            exit_status = execute_node(node->data.binary_op.right, shell_data, &child_pids);
            if (ft_lstsize(child_pids) > 0)
                exit_status = wait_for_children(child_pids);
            ft_lstclear(&child_pids, NULL);
            exit(exit_status);
        }
        xclose(pipe_fd[0]);
        xclose(pipe_fd[1]);
        ft_lstadd_back(pid_list, ft_lstnew((void *)(long)pid1));
        ft_lstadd_back(pid_list, ft_lstnew((void *)(long)pid2));
        // This return is a placeholder. The real status is determined by the caller
        // after waiting for the PIDs we just added to the list.
        return (0);
    }
    else if (node->type == NODE_AND || node->type == NODE_OR)
    {
        t_list *child_pids = NULL;

        // 1. Execute the left side.
        status = execute_node(node->data.binary_op.left, shell_data, &child_pids);
        // 2. Wait for the left side to finish to get its true status.
        if (ft_lstsize(child_pids) > 0)
            status = wait_for_children(child_pids);
        ft_lstclear(&child_pids, NULL);

        // 3. Conditionally execute the right side based on the left's status.
        if ((node->type == NODE_AND && status == 0) || \
            (node->type == NODE_OR && status != 0))
        {
            // 4. IMPORTANT: Execute AND WAIT for the right side to get its status.
            status = execute_node(node->data.binary_op.right, shell_data, &child_pids);
            if (ft_lstsize(child_pids) > 0)
                status = wait_for_children(child_pids);
            ft_lstclear(&child_pids, NULL);
        }
    }
    else if (node->type == NODE_GROUP)
    {
        // 关键步骤：递归调用 execute_node 来执行括号内的子树
        status = execute_node(node->data.group_node, shell_data, pid_list);
    }
    return (status);
}
