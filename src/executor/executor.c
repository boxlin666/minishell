/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:28:58 by helin             #+#    #+#             */
/*   Updated: 2025/09/24 20:01:06 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"
#include "minishell.h"
#include "stdio.h"


static pid_t get_last_pid(t_list *pid_list)
{
    if (!pid_list)
        return (-1);
    while (pid_list->next)
        pid_list = pid_list->next;
    return ((pid_t)(long)pid_list->content);
}

int wait_for_children(t_list *pid_list)
{
    pid_t   last_pid;
    pid_t   terminated_pid;
    int     status;
    int     last_status;

    if (!pid_list)
        return (0);
    last_pid = get_last_pid(pid_list);
    last_status = 0;
    // fprintf(stderr, "Debug: Last PID to monitor is %d\n", last_pid);
    while ((terminated_pid = waitpid(-1, &status, 0)) > 0)
    {
        // fprintf(stderr, "Debug: Process %d terminated with status %d\n", terminated_pid, status);
        if (terminated_pid == last_pid)
        {
            if (WIFEXITED(status))
                last_status = WEXITSTATUS(status);
            else if (WIFSIGNALED(status))
                last_status = 128 + WTERMSIG(status);
        }
    }
    return (last_status);
}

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
    // Special case for built-ins that must affect the parent shell.
    // if (ast_root->type == NODE_CMD && is_parent_builtin(ast_root->data.cmd_node))
    // {
    //     return (execute_parent_builtin(ast_root->data.cmd_node, shell_data));
    // }
    
    // 1. Handle all heredocs before forking.
    if (prepare_heredocs_ast(ast_root, shell_data) != 0)
        return (1); // Interrupted by user (e.g., Ctrl+C in heredoc)

    // 2. Recursively execute the AST. Check for immediate errors (e.g., fork failure).
    status = execute_node(ast_root, shell_data, &pid_list);
    if (status != 0) // An error occurred during setup/forking.
    {
        // Clean up any PIDs that might have been created before the error.
        wait_for_children(pid_list); // Wait for any stray processes
        ft_lstclear(&pid_list, NULL);
        return (status); // Return the specific error code.
    }
    
    // 3. Wait for all forked child processes to complete.
    status = wait_for_children(pid_list);
    
    // 4. Clean up the PID list to prevent memory leaks.
    ft_lstclear(&pid_list, NULL); // CRITICAL: This must be enabled.
    
    // 5. Return the actual final status of the command pipeline.
    return (status);
}
