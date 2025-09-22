/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/09/22 19:42:08 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <fcntl.h>

/**
 * @brief Sets up I/O redirections for a single command.
 * * This function iterates through the command's redirection list. It opens
 * files and prepares file descriptors for input and output. The final
 * valid input and output file descriptors are then duplicated to
 * STDIN_FILENO and STDOUT_FILENO, respectively.
 * * @param cmd The simple command to set up.
 * @return 0 on success, 1 on failure.
 */
int setup_redirections(t_simple_cmd *cmd)
{
    t_redir *current_redir;

    // Initialize with standard FDs. They will be updated if redirections exist.
    cmd->infile = STDIN_FILENO;
    cmd->outfile = STDOUT_FILENO;

    current_redir = cmd->redirs;
    while (current_redir)
    {
        // If a previous file was opened for this type of redirection, close it.
        // This handles cases like `cat < file1 < file2`, where only file2 matters.
        if (current_redir->type == REDIR_INPUT || current_redir->type == REDIR_HEREDOC)
        {
            if (cmd->infile != STDIN_FILENO)
                close(cmd->infile);
        }
        else // REDIR_OUT or REDIR_APPEND
        {
            if (cmd->outfile != STDOUT_FILENO)
                close(cmd->outfile);
        }

        // Open the file or use the heredoc fd based on the redirection type
        if (current_redir->type == REDIR_INPUT)
            cmd->infile = open(current_redir->target, O_RDONLY);
        else if (current_redir->type == REDIR_HEREDOC)
            cmd->infile = current_redir->heredoc_fd; // Assumed to be already open
        else if (current_redir->type == REDIR_OUTPUT)
            cmd->outfile = open(current_redir->target, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        else if (current_redir->type == _REDIR_APPEND)
            cmd->outfile = open(current_redir->target, O_WRONLY | O_CREAT | O_APPEND, 0644);

        // Check for an error after opening a file
        if (cmd->infile == -1 || cmd->outfile == -1)
        {
            // perror is useful as it prints the system error message
            perror(current_redir->target);
            return (1); // Return non-zero to indicate failure
        }
        current_redir = current_redir->next;
    }

    // After iterating through all redirections, apply the final ones.
    if (cmd->infile != STDIN_FILENO)
    {
        if (dup2(cmd->infile, STDIN_FILENO) == -1)
        {
            perror("dup2 (infile)");
            return (1);
        }
        close(cmd->infile); // The original fd is no longer needed
    }
    if (cmd->outfile != STDOUT_FILENO)
    {
        if (dup2(cmd->outfile, STDOUT_FILENO) == -1)
        {
            perror("dup2 (outfile)");
            return (1);
        }
        close(cmd->outfile); // The original fd is no longer needed
    }
    return (0); // Success
}
