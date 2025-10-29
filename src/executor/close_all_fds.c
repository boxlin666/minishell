/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_all_fds.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 16:19:27 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 21:47:40 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"

static void	close_and_free_fd(void *content)
{
	int	*fd_ptr;

	fd_ptr = (int *)content;
	if (fd_ptr != NULL)
	{
		if (*fd_ptr >= 0)
			close(*fd_ptr);
		free(fd_ptr);
	}
}

void	close_all_fds(t_exec_ctx *ctx)
{
	if (ctx == NULL || ctx->open_fds == NULL)
	{
		return ;
	}
	ft_lstclear(&(ctx->open_fds), &close_and_free_fd);
}
