/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 21:50:45 by helin             #+#    #+#             */
/*   Updated: 2025/09/17 21:51:34 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <unistd.h>
#include "xwarp.h"
#include "builtin.h"
// Forward declarations for static functions
static void	execute_command(t_cmd *cmd, t_shell_data *shell_data);
static void	handle_dups_and_redirections(t_cmd *cmd, int in_fd, int pipe_fd[2]);

/**
 * @brief Handles all I/O redirections for the child process.
 *
 * This function is responsible for setting up the standard input and output
 * for the command. It first redirects input from the previous pipe (`in_fd`),
 * then redirects output to the next pipe if it exists. Finally, it applies
 * any file-based redirections (e.g., <, >), which will correctly override
 * the pipe settings if specified. If any redirection fails, it exits.
 *
 * @param cmd The command to set up redirections for.
 * @param in_fd The read-end of the pipe from the previous command.
 * @param pipe_fd The pipe for communication with the next command.
 */
static void	handle_dups_and_redirections(t_cmd *cmd, int in_fd, int pipe_fd[2])
{
	// Redirect standard input from the previous command's output
	if (in_fd != STDIN_FILENO)
	{
		xdup2(in_fd, STDIN_FILENO);
		xclose(in_fd);
	}
	// If this command is part of a pipeline (i.e., not the last one)
	if (cmd->next)
	{
		// We don't need to read from the new pipe in this child
		xclose(pipe_fd[0]);
		// Redirect standard output to the write-end of the new pipe
		xdup2(pipe_fd[1], STDOUT_FILENO);
		xclose(pipe_fd[1]);
	}
	// Set up file-based redirections (<, >, >>, etc.)
	// This function should handle its own errors and print messages.
	if (setup_redirections(cmd) != 0)
		exit(1); // setup_redirections should now print its own error
	// Apply the final file descriptors from redirections.
	// This correctly overwrites the pipe FDs if a file redirection exists.
	if (cmd->infile != STDIN_FILENO)
		xdup2(cmd->infile, STDIN_FILENO);
	if (cmd->outfile != STDOUT_FILENO)
		xdup2(cmd->outfile, STDOUT_FILENO);
}

/**
 * @brief Executes the given command (either builtin or external).
 *
 * This function first checks if the command is a builtin. If so, it runs it
 * and exits with its status code. Otherwise, it prepares the environment
 * and attempts to execute an external command using execve. If execve fails,
 * it prints an error and exits with code 127 ("command not found").
 *
 * @param cmd The command to execute.
 * @param shell_data The shell's global data.
 */
static void	execute_command(t_cmd *cmd, t_shell_data *shell_data)
{
	char	**envp_array;

	// If there is no command (e.g., only redirections like '> file'), exit.
	if (!cmd->argv || !cmd->argv[0])
		exit(0);
	if (cmd->is_builtin)
		exit(exec_builtin(cmd->argv, &shell_data->env_list));
	else
	{
		envp_array = env_to_envp(shell_data->env_list);
		// Find the full path of the command
		// (Assuming a function `resolve_path` exists)
		// cmd->path = resolve_path(cmd->argv[0], envp_array); 
		execve(cmd->path, cmd->argv, envp_array);
		// If execve returns, an error occurred.
		perror(cmd->argv[0]);
		// free_string_array(envp_array); // Good practice, though process is exiting
		exit(127);
	}
}

/**
 * @brief The main routine for a forked child process.
 *
 * This function orchestrates the child's lifecycle. It first sets up all
 * necessary input/output redirections and then proceeds to execute the command.
 * This function will not return on success, as the child process will be
 * replaced by the new command or will exit.
 *
 * @param cmd The command this child is responsible for.
 * @param shell_data The shell's global data.
 * @param in_fd The file descriptor for standard input (from a previous pipe).
 * @param pipe_fd The pipe connecting to the next command.
 */
void	child_routine(t_cmd *cmd, t_shell_data *shell_data, int in_fd, int pipe_fd[2])
{
	handle_dups_and_redirections(cmd, in_fd, pipe_fd);
	execute_command(cmd, shell_data);
}
