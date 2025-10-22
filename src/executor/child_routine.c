/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 21:50:45 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 14:13:15 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "errno.h"
#include "executor.h"
#include "libft.h"
#include "utils.h"
#include "xwarp.h"
#include <sys/stat.h>
#include <unistd.h>

// int			setup_redirections(t_simple_cmd *cmd);

// /**
//  * @brief Handles errors after execve fails, prints a message, and exits.
//  * This function does not return.
//  * @param path The full path to the command that failed.
//  * @param argv The argument vector, argv[0] is the command name.
//  * @param envp The environment pointer array to be freed.
//  */
// static void	handle_exec_error(char *path, char **argv, char **envp)
// {
// 	// Print a standardized error message to STDERR.
// 	// Format: minishell: command_name: error_string
// 	ft_fprintf(2, "minishell: %s: %s\n", argv[0], strerror(errno));
// 	// Free allocated resources before exiting.
// 	free(path);
// 	// free_string_array(envp); // You should have a function to free char**
// 	(void)envp;
// 	// Exit with the appropriate status code based on the error.
// 	if (errno == ENOENT)
// 	{
// 		// ENOENT: No such file or directory.
// 		// This can mean the command itself is not found, or a script
// 		// interpreter is not found. The standard exit code is 127.
// 		exit(CMD_NOT_FOUND);
// 	}
// 	if (errno == EACCES)
// 	{
// 		// EACCES: Permission denied.
// 		// This usually means the file is not executable.
// 		// The standard exit code is 126.
// 		exit(CMD_NOT_EXECUTE);
// 	}
// 	// For all other errors (e.g., ENOMEM), exit with a generic failure code.
// 	exit(EXIT_FAILURE);
// }

// /**
//  * @brief This is a suggested helper function to centralize path validation.
//  * It checks if a path is valid, not a directory, and executable.
//  * @return 0 on success, or the corresponding error code on failure.
//  */
// static int	validate_path(const char *path, const char *cmd_name)
// {
//     struct stat path_stat;

//     // First, check if the path even exists.
//     if (stat(path, &path_stat) != 0)
//     {
//         // If stat fails, it means the file/directory doesn't exist.
//         ft_fprintf(2, "minishell: %s: No such file or directory\n", cmd_name);
//         return (127);
//     }

//     // Next, check if the path points to a directory.
//     if (S_ISDIR(path_stat.st_mode) )
//     {
//         ft_fprintf(2, "minishell: %s: Is a directory\n", cmd_name);
//         return (126); // Standard exit code for "cannot execute"
//     }

//     // Finally, check for execute permissions for the user.
//     if (access(path, X_OK) != 0)
//     {
//         ft_fprintf(2, "minishell: %s: Permission denied\n", cmd_name);
//         return (126); // Standard exit code for "cannot execute"
//     }

//     // If all checks pass, return 0 for success.
//     return (0);
// }

// static void	prepare_and_execute(t_simple_cmd *cmd, t_shell_data *shell_data)
// {
// 	char	*path;
// 	char	**envp;
// 	int		exit_code;

// 	if (cmd->argv == NULL || cmd->argv[0] == NULL)
// 		exit(EXIT_SUCCESS);
// 	// Step 1: Resolve the path.
// 	// If command contains a '/',
// 	//	treat it as a direct path (relative or absolute).

// 	if (ft_strchr(cmd->argv[0], '/'))
// 		path = ft_strdup(cmd->argv[0]);
// 	else
// 	{ // Otherwise, search for the command in PATH (or CWD if PATH is unset).
// 		path = find_cmd_path(cmd->argv[0], shell_data->env_list);
// 	}
// 	// Step 2: Validate the path.
// 	// If path is NULL, it means find_cmd_path failed to find it.
// 	if (!path  || ft_strcmp(cmd->argv[0], ".") == 0 || ft_strcmp(cmd->argv[0], "..") == 0)
// 	{
// 		ft_fprintf(2, "minishell: %s: command not found\n", cmd->argv[0]);
// 		// free_all_child_resources(...)
// 		exit(CMD_NOT_FOUND);
// 	}
// 	// Centralized validation for both direct and searched paths.
// 	exit_code = validate_path(path, cmd->argv[0]);
// 	if (exit_code != 0)
// 	{
// 		free(path);
// 		// free_all_child_resources(...)
// 		exit(exit_code);
// 	}
// 	// Step 3: Prepare environment and execute.
// 	envp = env_to_envp(shell_data->env_list);
// 	if (!envp)
// 	{
// 		free(path);
// 		perror("minishell: envp allocation");
// 		exit(EXIT_FAILURE);
// 	}
// 	execve(path, cmd->argv, envp);
// 	// If execve returns, it's an error.
// 	handle_exec_error(path, cmd->argv, envp);
// }

// /**
//  * @brief The main routine that runs inside a forked child process.
//  * It sets up I/O and executes the command. Must not return on success.
//  *
//  * @param cmd The command to execute.
//  * @param shell_data Shell data with environment variables.
//  */
// void    child_routine(t_simple_cmd *cmd, t_shell_data *shell_data)
// {
//     int status;

//     // In the child, first set up all I/O redirections.
//     // If redirection fails (e.g., file cannot be opened), exit with failure.
//     // This part must run *before* the command check,
//     // to handle cases like '> file'.
//     if (setup_redirections(cmd) != 0)
//         exit(EXIT_FAILURE);

//     // --- THIS IS THE FIX ---
//     // Check if there is actually a command to run.
//     // If cmd->argv or cmd->argv[0] is NULL, it's an "empty command"
//     // (like the right side of 'echo | > out.txt').
//     // Bash treats this as a success (exit 0).
//     if (!cmd->argv || !cmd->argv[0])
//     {
//         // We have successfully set up redirections (creating out.txt)
//         // and now we exit successfully, just like bash.
//         exit(0);
//     }
//     // --- END OF FIX ---

//     // If we are here, cmd->argv[0] is valid.
//     if (is_builtin(cmd->argv[0]))
//     {
//         status = exec_builtin(cmd->argv, shell_data);
//         exit(status);
//     }
//     else
//         // Delegate the core logic of command execution to a helper function.
//         prepare_and_execute(cmd, shell_data);
// }
