/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:02:55 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 20:37:43 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/**
 * @brief Restores the original STDIN/STDOUT and closes redirection FDs.
 *
 * This function is the counterpart to `setup_node_io`. It performs two tasks:
 * 1. Closes the file descriptors that were opened for redirection
 * (now stored in ctx->in_fd and ctx->out_fd), unless they are
 * the original STDIN/STDOUT.
 * 2. Restores STDIN_FILENO and STDOUT_FILENO to their original state
 * from the `original_fds` backup using dup2.
 * 3. Closes the backup FDs in `original_fds`.
 *
 * This function is called in the parent process after:
 * - A parent builtin has run (e.g., `export > file`).
 * - A child process has been forked (to clean up the parent's FDs).
 * - An error occurs during setup (to clean up).
 *
 * @param ctx           The execution context containing the FDs that were used.
 * @param original_fds  An array (int[2]) containing the *backup* FDs for
 * the original STDIN (at [0]) and STDOUT (at [1]).
 */
void    restore_node_io(t_exec_ctx *ctx, int original_fds[2])
{
    // Task 1: Close the FDs that were opened by setup_node_io.
    // We must check that they are not STDIN/STDOUT, in case
    // no redirection occurred.
    if (ctx->in_fd != STDIN_FILENO)
    {
        close(ctx->in_fd);
        // We also reset the context, though this isn't strictly
        // necessary as it's usually on the stack.
        ctx->in_fd = STDIN_FILENO;
    }
    if (ctx->out_fd != STDOUT_FILENO)
    {
        close(ctx->out_fd);
        ctx->out_fd = STDOUT_FILENO;
    }

    // Task 2: Restore the original STDIN and STDOUT for the parent process.
    // This is critical for parent builtins (like 'export > file') so that
    // the shell's output isn't permanently redirected to 'file'.
    // It's also good practice to restore after forking.
    if (dup2(original_fds[0], STDIN_FILENO) == -1)
        perror("minishell: dup2 restore_stdin");
    if (dup2(original_fds[1], STDOUT_FILENO) == -1)
        perror("minishell: dup2 restore_stdout");

    // Task 3: Close the backup FDs, as they are now restored.
    close(original_fds[0]);
    close(original_fds[1]);
}
