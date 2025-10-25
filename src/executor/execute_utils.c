/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:02:55 by helin             #+#    #+#             */
/*   Updated: 2025/10/25 19:26:10 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/**
 * @brief (Corrected) Restores original STDIN/STDOUT and closes redirection FDs.
 *
 * This function robustly restores I/O by checking for valid FDs.
 * It assumes uninitialized/invalid FDs are marked with -1.
 *
 * @param ctx           The execution context.
 * @param original_fds  An array (int[2]) containing backup FDs for
 * STDIN [0] and STDOUT [1].
 * MUST be initialized to {-1, -1} by the caller.
 */
void    restore_node_io(t_exec_ctx *ctx, int original_fds[2])
{
    // Task 1: Close the file descriptors that were opened for redirection.
    // We must check that they are not STDIN/STDOUT and are not -1.
    if (ctx->in_fd != STDIN_FILENO && ctx->in_fd != -1)
        close(ctx->in_fd);
    if (ctx->out_fd != STDOUT_FILENO && ctx->out_fd != -1)
        close(ctx->out_fd);

    // Reset context FDs to their default state for clarity
    ctx->in_fd = STDIN_FILENO;
    ctx->out_fd = STDOUT_FILENO;

    // Task 2: Restore STDIN from backup, ONLY if backup FD is valid.
    if (original_fds[0] != -1)
    {
        // This is a critical operation. If it fails, the shell's
        // STDIN is corrupted, and we must exit.
        if (dup2(original_fds[0], STDIN_FILENO) == -1)
        {
            perror("minishell: fatal error restoring STDIN");
            // Here you might have a global cleanup function before exit
            exit(1);
        }
        // Only close the backup *after* it has been successfully dup2'd.
        close(original_fds[0]);
    }

    // Task 3: Restore STDOUT from backup, ONLY if backup FD is valid.
    if (original_fds[1] != -1)
    {
        // This is also a critical operation.
        if (dup2(original_fds[1], STDOUT_FILENO) == -1)
        {
            perror("minishell: fatal error restoring STDOUT");
            // Here you might have a global cleanup function before exit
            exit(1);
        }
        // Close the backup FD.
        close(original_fds[1]);
    }
}
