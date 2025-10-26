/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_all_fds.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 16:19:27 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 16:19:42 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"executor.h"
#include"libft.h"

/**
 * @brief A 'del' function for ft_lstclear to close and free an FD pointer.
 *
 * This function is passed to ft_lstclear. It takes the 'content'
 * of a t_list node, which is assumed to be an (int *) pointer
 * to a file descriptor. It closes the FD and then frees the pointer.
 * This is the custom cleanup routine for each node in our open_fds list.
 *
 * @param content A void* pointing to an (int*) which holds the FD.
 */
static void    close_and_free_fd(void *content)
{
    int *fd_ptr; // This is the (int *) we allocated in add_fd_to_close_list

    fd_ptr = (int *)content;
    if (fd_ptr != NULL)
    {
        // Close the file descriptor if it's a valid, open one
        // (Checking >= 0 is a good practice, though std FDs should not be in this list)
        if (*fd_ptr >= 0)
        {
            close(*fd_ptr);
        }

        // Free the memory for the (int *) pointer itself
        free(fd_ptr);
    }
}

/**
 * @brief  Closes all file descriptors stored in the ctx->open_fds list,
 * and then clears the list itself using ft_lstclear.
 *
 * This is the 42-compliant way to clean up the FD list. It uses
 * ft_lstclear with our custom 'del' function (close_and_free_fd)
 * to handle closing the FD and freeing the associated memory for each node.
 * After this, ctx->open_fds will be set to NULL.
 *
 * @param ctx The execution context containing the list of FDs to close.
 */
void    close_all_fds(t_exec_ctx *ctx)
{
    // If context is NULL or the list is already empty, do nothing.
    if (ctx == NULL || ctx->open_fds == NULL)
    {
        return;
    }

    // ft_lstclear will:
    // 1. Go to each node.
    // 2. Pass its 'content' to close_and_free_fd.
    // 3. free() the node.
    // 4. Finally, set *(ctx->open_fds) to NULL.
    ft_lstclear(&(ctx->open_fds), &close_and_free_fd);
}
