/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 21:50:45 by helin             #+#    #+#             */
/*   Updated: 2025/09/20 19:44:47 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <unistd.h>
#include "xwarp.h"
#include "builtin.h"
#include "utils.h"

/**
 * @brief The routine that runs inside a forked child process.
 * It sets up I/O and executes the command. It must not return on success.
 * @param cmd The command to execute.
 * @param shell_data Shell data with environment variables.
 */
void child_routine(t_simple_cmd *cmd, t_shell_data *shell_data)
{
    char    *path;
    char    **envp;

    // In the child, first set up all I/O redirections.
    if (setup_redirections(cmd) != 0)
    {
        // If redirection fails (e.g., file not found), exit the child.
        // The error message should be printed inside setup_redirections.
        exit(1);
    }
    // If the command is empty (e.g., just redirections "> out"), exit successfully.
    if (cmd->argv == NULL || cmd->argv[0] == NULL)
        exit(0);

    // Find the full path of the command (e.g., /bin/ls).
    path = find_cmd_path(cmd->argv[0], shell_data->env_list);
    if (!path)
    {
        // If command is not found, print error to stderr and exit with code 127.
        ft_putstr_fd("minishell: ", 2);
        ft_putstr_fd(cmd->argv[0], 2);
        ft_putstr_fd(": command not found\n", 2);
        exit(127);
    }

    // Convert env list to char** for execve.
    envp = env_to_envp(shell_data->env_list);
    if (!envp)
    {
        // If memory allocation fails, clean up and exit.
        free(path);
        perror("minishell: failed to allocate memory for environment");
        exit(1);
    }

    // Execute the command. This will replace the child process image.
    execve(path, cmd->argv, envp);

    // If execve returns, it means an error occurred.
    // This part is only reached if execve fails.
    ft_putstr_fd("minishell: ", 2);
    ft_putstr_fd(cmd->argv[0], 2);
    ft_putstr_fd(": ", 2);
    // Use perror to print a system error message (e.g., "Permission denied").
    perror(NULL);
    free(path);
    free_split(envp); // Helper to free the whole array
    // Exit with 126 if execve fails due to permissions/format issues.
    exit(126);
}
