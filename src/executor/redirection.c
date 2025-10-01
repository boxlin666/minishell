/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/01 10:31:31 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <fcntl.h>

/**
 * @brief Closes the infile and outfile for a command if they are not
 * standard file descriptors (STDIN_FILENO or STDOUT_FILENO).
 * @param cmd The command structure containing the file descriptors.
 */
static void close_cmd_fds(t_simple_cmd *cmd)
{
    // If infile was redirected, close it.
	if (cmd->infile != STDIN_FILENO)
		close(cmd->infile);
    // If outfile was redirected, close it.
	if (cmd->outfile != STDOUT_FILENO)
		close(cmd->outfile);
}

/**
 * @brief Sets up file redirections for a simple command.
 * It processes a list of redirections, opening files and handling errors.
 * Finally, it uses dup2 to apply the final redirections to STDIN and STDOUT.
 *
 * @param cmd The command to set up redirections for.
 * @return Returns 0 on success, and 1 on failure.
 */
int setup_redirections(t_simple_cmd *cmd)
{
	t_list	*redir_node;
	t_redir	*redir;
	int		new_fd;

	// 1. Initialize file descriptors to standard ones.
	cmd->infile = STDIN_FILENO;
	cmd->outfile = STDOUT_FILENO;
	redir_node = cmd->redirs;
	// 2. Loop through the redirections list safely.
	while (redir_node != NULL)
	{
		redir = (t_redir *)redir_node->content;
		new_fd = -1; // Reset fd for each iteration.

		// 3. Open the file or get the fd based on redirection type.
		if (redir->type == REDIR_INPUT)
			new_fd = open(redir->filename, O_RDONLY);
		else if (redir->type == REDIR_HEREDOC)
			new_fd = redir->heredoc_fd; // Heredoc fd is pre-opened.
		else if (redir->type == REDIR_OUTPUT)
			new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		else if (redir->type == _REDIR_APPEND) // Corrected typo.
			new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
		
		// 4. Robust error handling.
		// If open() failed (and it wasn't a heredoc), we must stop.
		if (new_fd == -1 && redir->type != REDIR_HEREDOC)
		{
			perror(redir->filename);
			// IMPORTANT: Clean up any FDs opened before this failure.
			close_cmd_fds(cmd);
			return (1);
		}

		// 5. Close the previous fd and assign the new one.
		if (redir->type == REDIR_INPUT || redir->type == REDIR_HEREDOC)
		{
			if (cmd->infile != STDIN_FILENO)
				close(cmd->infile);
			cmd->infile = new_fd;
		}
		else // REDIR_OUTPUT or REDIR_APPEND
		{
			if (cmd->outfile != STDOUT_FILENO)
				close(cmd->outfile);
			cmd->outfile = new_fd;
		}
		redir_node = redir_node->next;
	}

	// 6. Apply the final file descriptors using dup2.
	if (cmd->infile != STDIN_FILENO && dup2(cmd->infile, STDIN_FILENO) == -1)
	{
		perror("dup2 infile");
		close_cmd_fds(cmd); // Clean up on dup2 failure too.
		return (1);
	}
	if (cmd->outfile != STDOUT_FILENO && dup2(cmd->outfile, STDOUT_FILENO) == -1)
	{
		perror("dup2 outfile");
		close_cmd_fds(cmd); // Clean up on dup2 failure too.
		return (1);
	}
	
	// 7. After successful duplication, close the original fds.
	close_cmd_fds(cmd);
	return (0);
}
