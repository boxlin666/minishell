/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_single_command.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:40:12 by helin             #+#    #+#             */
/*   Updated: 2025/09/20 19:49:38 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "builtin.h"
/**
 * @brief Executes a single t_simple_cmd node.
 * It handles forking and executing both built-ins (in a child for pipelines) 
 * and external commands. Note: Built-ins that must modify the parent shell
 * (like cd, exit, export) are handled separately before this function is called.
 * @param cmd The command to execute.
 * @param shell_data The main shell data structure.
 * @param pid_list A list to store the PID of the new child process.
 * @return Returns 0 on success in the parent, 1 on critical failure (like fork).
 */
int execute_simple_command(t_simple_cmd *cmd, t_shell_data *shell_data, t_list **pid_list)
{
    pid_t   pid;
    t_list  *new_node;

    // If the command is empty (e.g., just redirections like '> file'), 
    // the redirections are handled, but there's nothing to execute.
    if (!cmd || !cmd->argv || !cmd->argv[0])
        return (0); // SUCCESS

    pid = fork();
    if (pid == -1)
    {
        perror("minishell: fork");
        return (1); // ERROR
    }
    if (pid == 0)
    {
        // --- Child Process ---
        // This process will be replaced by the new command via execve,
        // or it will exit after running a built-in.
        if (is_builtin(cmd->argv[0]))
        {
            // Execute built-in (like echo, pwd in a pipeline) and exit with its status.
            exit(exec_builtin(cmd->argv, &shell_data->env_list));
        }
        else
        {
            // For external commands, this routine handles path finding,
            // redirections, and finally calls execve.
            // child_routine should not return on success; it exits on failure.
            child_routine(cmd, shell_data);
        }
    }
    
    // --- Parent Process ---
    // The parent's job is to record the child's PID and continue.
    
    // Create a new list node to store the child's PID.
    // The cast `(void *)(long)pid` is a common technique to store an integer
    // in a `void*` pointer without needing to allocate memory for it.
    new_node = ft_lstnew((void *)(long)pid);
    if (!new_node)
    {
        // If malloc fails, we are in a critical state.
        perror("minishell: malloc");
        // It's good practice to kill the orphaned child process we just created.
        kill(pid, SIGKILL);
        return (1); // ERROR
    }
    // Add the new node to the back of our PID list. This list will be used
    // later to wait for all child processes in a pipeline to complete.
    ft_lstadd_back(pid_list, new_node);
    
    return (0); // SUCCESS in parent
}

