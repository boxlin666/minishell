/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:37:56 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 12:37:37 by helin            ###   ########.fr       */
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

    // For simple commands, call your existing function
    if (node->type == NODE_CMD)
        return (execute_simple_command(node->data.cmd_node, shell_data, pid_list));

    // ============ 这是修改的核心 ============
    else if (node->type == NODE_PIPE)
    {
        t_list *cmd_list = NULL;

        // 1. Flatten the pipe AST into a simple list of command nodes
        //    e.g., PIPE(PIPE(A, B), C) -> [A, B, C]
        flatten_pipeline(node, &cmd_list);

        // 2. Call the new iterative executor
        //    This function forks N times and adds all N pids to the list
        status = execute_pipeline(cmd_list, shell_data, pid_list);

        // 3. Clean up the temporary list structure
        //    (We pass NULL as del_f, as we don't want to free the AST nodes)
        ft_lstclear(&cmd_list, NULL);

        // Return the launch status (0 on success)
        // The *actual* exit status of the pipeline will be determined
        // by the caller, who will call wait_for_children(pid_list).
        return (status);
    }
    // ==========================================

    else if (node->type == NODE_AND || node->type == NODE_OR)
    {
        t_list *child_pids = NULL;

        // (你的 AND/OR 逻辑是正确的，保持不变)
        // 1. Execute and WAIT for the left side
        status = execute_node(node->data.binary_op.left, shell_data, &child_pids);
        if (ft_lstsize(child_pids) > 0)
            status = wait_for_children(child_pids);
        ft_lstclear(&child_pids, NULL);

        // 2. Conditionally execute the right side
        if ((node->type == NODE_AND && status == 0) || \
            (node->type == NODE_OR && status != 0))
        {
            // 3. Execute and WAIT for the right side
            status = execute_node(node->data.binary_op.right, shell_data, &child_pids);
            if (ft_lstsize(child_pids) > 0)
                status = wait_for_children(child_pids);
            ft_lstclear(&child_pids, NULL);
        }
    }
    else if (node->type == NODE_GROUP)
    {
        // (你的 NODE_GROUP 逻辑保持不变)
        // (按你要求，不作为 subshell，只是递归执行)
        status = execute_node(node->data.group_node, shell_data, pid_list);
    }
    return (status);
}
