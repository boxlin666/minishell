/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:28:58 by helin             #+#    #+#             */
/*   Updated: 2025/09/19 21:37:19 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"
#include "minishell.h"

/**
 * @brief Main entry point for the AST executor.
 * Orchestrates heredoc preparation, execution, and waiting for children.
 * @param ast_root The root of the Abstract Syntax Tree.
 * @param shell_data The main shell data structure.
 * @return The exit status of the last executed command.
 */
int executor(t_ast_node *ast_root, t_shell_data *shell_data)
{
    t_list *pid_list;
    int    status;

    pid_list = NULL;
    // Special case: a single built-in that must affect the parent shell.
    // if (ast_root->type == NODE_CMD && is_parent_builtin(ast_root->data.cmd_node))
    // {
    //     return (execute_parent_builtin(ast_root->data.cmd_node, shell_data));
    // }
    
    // 1. Handle all heredocs before forking.
    if (prepare_heredocs_ast(ast_root, shell_data) != 0)
        return (1); // Interrupted by user (e.g., Ctrl+C in heredoc)

    // 2. Recursively execute the AST.
    status = execute_node(ast_root, shell_data, &pid_list);
    
    // 3. Wait for all forked child processes to complete.
    status = wait_for_children(pid_list);
    
    // 4. Clean up the PID list.
    // ft_lstclear(&pid_list, NULL);
    (void)status; // Placeholder
    return (0);
}

/**
 * @brief Waits for all PIDs in the list to terminate.
 * @param pid_list The list of PIDs to wait for.
 * @return The exit status of the last PID in the list.
 */
int wait_for_children(t_list *pid_list)
{
    int     status;
    int     last_status;
    pid_t   pid;

    last_status = 0;
    while (pid_list)
    {
        pid = (pid_t)(long)pid_list->content;
        if (waitpid(pid, &status, 0) > 0)
        {
            if (WIFEXITED(status))
                last_status = WEXITSTATUS(status);
            // You might want to handle other statuses (e.g., signals) here.
        }
        pid_list = pid_list->next;
    }
    return (last_status);
}
