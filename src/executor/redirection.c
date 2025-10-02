/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/02 08:03:20 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <fcntl.h>

/**
 * @brief Closes the infile and outfile for a command if they have been
 * redirected (i.e., not standard FDs).
 * @param cmd The command structure containing the file descriptors.
 */
static void	close_cmd_fds(t_simple_cmd *cmd)
{
	// If infile was redirected from the standard input, close it.
	if (cmd->infile != STDIN_FILENO)
		close(cmd->infile);
	// If outfile was redirected from the standard output, close it.
	if (cmd->outfile != STDOUT_FILENO)
		close(cmd->outfile);
}

/**
 * @brief Opens a file based on the redirection type.
 * @param redir The redirection info (type, filename, heredoc_fd).
 * @return The new file descriptor on success, -1 on failure.
 */
static int	open_file_for_redir(t_redir *redir)
{
	int	new_fd;

	new_fd = -1;
	if (redir->type == REDIR_INPUT)
		new_fd = open(redir->filename, O_RDONLY);
	else if (redir->type == REDIR_HEREDOC)
		new_fd = redir->heredoc_fd; // Use the pre-opened fd for heredoc.
	else if (redir->type == REDIR_OUTPUT)
		new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == _REDIR_APPEND)
		new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	// After attempting to get the fd, check for errors.
	// This now correctly handles a failed heredoc_fd as well.
	if (new_fd == -1)
	{
		// Only call perror if there's a filename, which heredoc doesn't have.
		if (redir->type != REDIR_HEREDOC)
			perror(redir->filename);
		else
			// You might want a generic error message for heredoc failure.
			ft_putstr_fd("minishell: heredoc: error\n", STDERR_FILENO);
	}
	return (new_fd);
}

/**
 * @brief Applies all redirections in the list to the command.
 * It opens files sequentially and ensures only the last input/output
 * redirections are effective.
 * @param cmd The command to process redirections for.
 * @return 0 on success, 1 on failure.
 */
static int	apply_redirections(t_simple_cmd *cmd)
{
	t_list	*redir_node;
	t_redir	*redir;
	int		new_fd;

	redir_node = cmd->redirs;
	while (redir_node != NULL)
	{
		redir = (t_redir *)redir_node->content;
		new_fd = open_file_for_redir(redir);
		if (new_fd == -1)
			return (1); // Failure, error message was printed in helper.
		// If it's an input redirection, update the infile.
		if (redir->type == REDIR_INPUT || redir->type == REDIR_HEREDOC)
		{
			// Close the previously opened infile if it wasn't stdin.
			if (cmd->infile != STDIN_FILENO)
				close(cmd->infile);
			cmd->infile = new_fd;
		}
		// If it's an output redirection, update the outfile.
		else
		{
			// Close the previously opened outfile if it wasn't stdout.
			if (cmd->outfile != STDOUT_FILENO)
				close(cmd->outfile);
			cmd->outfile = new_fd;
		}
		redir_node = redir_node->next;
	}
	return (0);
}

/**
 * @brief Duplicates the final infile/outfile to STDIN/STDOUT.
 * This is the final step to make the redirections take effect for the command.
 * It also cleans up by closing the original fds after duplication.
 * @param cmd The command with the final fds set.
 * @return 0 on success, 1 on failure.
 */
static int	duplicate_and_close_fds(t_simple_cmd *cmd)
{
	// Redirect standard input if cmd->infile is not the default.
	if (cmd->infile != STDIN_FILENO)
	{
		if (dup2(cmd->infile, STDIN_FILENO) == -1)
		{
			perror("dup2 infile");
			return (1);
		}
	}
	// Redirect standard output if cmd->outfile is not the default.
	if (cmd->outfile != STDOUT_FILENO)
	{
		if (dup2(cmd->outfile, STDOUT_FILENO) == -1)
		{
			perror("dup2 outfile");
			return (1);
		}
	}
	// After successful duplication, the original fds are no longer needed.
	close_cmd_fds(cmd);
	return (0);
}

/**
 * @brief Sets up all I/O redirections for a simple command.
 * This function orchestrates opening files, applying redirections, and
 * duplicating file descriptors to standard I/O.
 * @param cmd The command to set up redirections for.
 * @return Returns 0 on success, and 1 on failure.
 */
int	setup_redirections(t_simple_cmd *cmd)
{
	// Initialize file descriptors to standard ones.
	cmd->infile = STDIN_FILENO;
	cmd->outfile = STDOUT_FILENO;
	// Step 1: Process the list of redirections, opening files and handling errors.
	if (apply_redirections(cmd) != 0)
	{
		// If redirection processing failed, clean up any opened fds and exit.
		close_cmd_fds(cmd);
		return (1);
	}
	// Step 2: Apply the final file descriptors to STDIN and STDOUT.
	if (duplicate_and_close_fds(cmd) != 0)
	{
		// If dup2 failed, cleanup is already attempted in the helper,
		// but we still need to return an error.
		close_cmd_fds(cmd); // Ensure cleanup in case of partial success.
		return (1);
	}
	return (0);
}
