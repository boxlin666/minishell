/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 21:50:45 by helin             #+#    #+#             */
/*   Updated: 2025/10/06 20:22:17 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <unistd.h>
#include "xwarp.h"
#include <sys/stat.h>
#include "builtin.h"
#include "utils.h"
#include "errno.h"
#include "libft.h"

int     setup_redirections(t_simple_cmd *cmd);

/**
 * @brief Handles errors after execve fails, prints a message, and exits.
 * This function does not return.
 * @param path The full path to the command that failed.
 * @param argv The argument vector, argv[0] is the command name.
 * @param envp The environment pointer array to be freed.
 */
static void	handle_exec_error(char *path, char **argv, char **envp)
{
	// Print a standardized error message to STDERR.
	// Format: minishell: command_name: error_string
	ft_fprintf(2, "minishell: %s: %s\n", argv[0], strerror(errno));

	// Free allocated resources before exiting.
	free(path);
	// free_string_array(envp); // You should have a function to free char**
	(void)envp;
	// Exit with the appropriate status code based on the error.
	if (errno == ENOENT)
	{
		// ENOENT: No such file or directory.
		// This can mean the command itself is not found, or a script
		// interpreter is not found. The standard exit code is 127.
		exit(CMD_NOT_FOUND);
	}
	if (errno == EACCES)
	{
		// EACCES: Permission denied.
		// This usually means the file is not executable.
		// The standard exit code is 126.
		exit(CMD_NOT_EXECUTE);
	}

	// For all other errors (e.g., ENOMEM), exit with a generic failure code.
	exit(EXIT_FAILURE);
}

/**
 * @brief Prepares environment and path, then attempts to execute the command.
 * On failure, it calls the error handler, so it doesn't return on error either.
 * @param cmd The command to execute.
 * @param shell_data Shell data with environment variables.
 */
static void	prepare_and_execute(t_simple_cmd *cmd, t_shell_data *shell_data)
{
	char	*path;
	char	**envp;
	struct stat path_stat;
	// If there's no command (e.g., just redirections like "> out"),
	// exit successfully.
	if (cmd->argv == NULL || cmd->argv[0] == NULL)
		exit(EXIT_SUCCESS);

	// Find the full path of the command (e.g., /bin/ls).
	path = find_cmd_path(cmd->argv[0], shell_data->env_list);
	if (!path)
    {
        // If find_cmd_path returns NULL, the command is definitively not found in PATH.
        ft_fprintf(2, "minishell: %s: command not found\n", cmd->argv[0]);
        // free_all_child_resources(NULL, NULL, shell_data); // Free everything before exit
        exit(CMD_NOT_FOUND);
    }

    // Check if the resolved path points to a directory.
    if (stat(path, &path_stat) == 0 && S_ISDIR(path_stat.st_mode))
    {
        ft_fprintf(2, "minishell: %s: Is a directory\n", cmd->argv[0]);
        // free_all_child_resources(path, NULL, shell_data);
        exit(CMD_NOT_EXECUTE);
    }

	// Convert our environment linked list to a char** for execve.
	envp = env_to_envp(shell_data->env_list);
	if (!envp)
	{
		// Handle memory allocation failure for the environment array.
		free(path);
		perror("minishell: envp allocation");
		exit(EXIT_FAILURE);
	}

	// Execute the command. This will replace the current process image.
	// If it returns, an error has occurred.
	execve(path, cmd->argv, envp);

	// If execve returns, it's always an error. Call the dedicated handler.
	handle_exec_error(path, cmd->argv, envp);
}

/**
 * @brief The main routine that runs inside a forked child process.
 * It sets up I/O and executes the command. Must not return on success.
 * @param cmd The command to execute.
 * @param shell_data Shell data with environment variables.
 */
void	child_routine(t_simple_cmd *cmd, t_shell_data *shell_data)
{
	int status;
	// In the child, first set up all I/O redirections.
	// If redirection fails (e.g., file cannot be opened), exit with failure.
	if (setup_redirections(cmd) != 0)
		exit(EXIT_FAILURE);

	if(is_builtin(cmd->argv[0]))
	{
		status = exec_builtin(cmd->argv, shell_data);
		exit(status);
	}
	else
	// Delegate the core logic of command execution to a helper function.
		prepare_and_execute(cmd, shell_data);
}
