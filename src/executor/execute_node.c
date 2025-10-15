/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:37:56 by helin             #+#    #+#             */
/*   Updated: 2025/10/15 14:00:56 by helin            ###   ########.fr       */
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
        int pipe_fd[2];
        pid_t pid1, pid2;

        xpipe(pipe_fd);
        pid1 = xfork();
        if (pid1 == 0)
        {
            // --- Left child of pipe ---
            t_list *child_pids = NULL;
            int exit_status;

            setup_signal_child();
            xclose(pipe_fd[0]);
            xdup2(pipe_fd[1], STDOUT_FILENO);
            xclose(pipe_fd[1]);

            // The child executes its subtree with its OWN pid list.
            execute_node(node->data.binary_op.left, shell_data, &child_pids);

            // The child MUST wait for its OWN children before exiting.
            exit_status = wait_for_children(child_pids);
            ft_lstclear(&child_pids, NULL);
            exit(exit_status);
        }
        pid2 = xfork();
        if (pid2 == 0)
        {
            // --- Right child of pipe ---
            t_list *child_pids = NULL;
            int exit_status;

            setup_signal_child();
            xclose(pipe_fd[1]);
            xdup2(pipe_fd[0], STDIN_FILENO);
            xclose(pipe_fd[0]);

            execute_node(node->data.binary_op.right, shell_data, &child_pids);
            exit_status = wait_for_children(child_pids);
            ft_lstclear(&child_pids, NULL);
            exit(exit_status);
        }
        xclose(pipe_fd[0]);
        xclose(pipe_fd[1]);

        // The parent only tracks its direct children (pid1 and pid2).
        ft_lstadd_back(pid_list, ft_lstnew((void *)(long)pid1));
        ft_lstadd_back(pid_list, ft_lstnew((void *)(long)pid2));
    }
    // For AND, we must execute, WAIT, check status, then maybe execute again.
    else if (node->type == NODE_AND)
    {
        t_list *left_pids = NULL;

        // 1. Execute the left side, collecting its PIDs in a temporary list.
        execute_node(node->data.binary_op.left, shell_data, &left_pids);
        // 2. CRITICAL: Wait for the left side to finish and get its true exit status.
        status = wait_for_children(left_pids);
        // 3. Clean up the temporary list.
        ft_lstclear(&left_pids, NULL);

        // 4. Only if the left side succeeded (status == 0), execute the right side.
        // The right side's PIDs are added to the main list passed from the caller.
        if (status == 0)
            status = execute_node(node->data.binary_op.right, shell_data, pid_list);
    }
    // For OR, the logic is similar but the condition is inverted.
    else if (node->type == NODE_OR)
    {
        t_list *left_pids = NULL;

        execute_node(node->data.binary_op.left, shell_data, &left_pids);
        status = wait_for_children(left_pids);
        ft_lstclear(&left_pids, NULL);

        // Only if the left side FAILED (status != 0), execute the right side.
        if (status != 0)
            status = execute_node(node->data.binary_op.right, shell_data, pid_list);
    }
    else if (node->type == NODE_GROUP)
    {
        // 关键步骤：递归调用 execute_node 来执行括号内的子树
        status = execute_node(node->data.group_node, shell_data, pid_list);
    }
    return (status);
}
