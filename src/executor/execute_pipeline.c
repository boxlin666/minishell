/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:35:34 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 21:53:34 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <errno.h>
#include <stdio.h>
#include <unistd.h>

void	add_fd_to_close_list(t_exec_ctx *ctx, int fd)
{
	int		*fd_ptr;
	t_list	*new_node;

	if (fd < 0)
		return ;
	fd_ptr = (int *)malloc(sizeof(int));
	if (!fd_ptr)
		exit(ENOMEM);
	*fd_ptr = fd;
	new_node = ft_lstnew(fd_ptr);
	if (!new_node)
	{
		free(fd_ptr);
		exit(ENOMEM);
	}
	ft_lstadd_front(&(ctx->open_fds), new_node);
}

static int	run_pipe_execution(t_ast_node *root, t_ast_node *node,
		t_exec_ctx *ctx, int pipe_fds[2])
{
	int		right_side_status;
	int		original_in_fd;
	int		original_out_fd;
	bool	original_is_pipe;

	original_in_fd = ctx->in_fd;
	original_out_fd = ctx->out_fd;
	original_is_pipe = ctx->is_pipe;
	ctx->out_fd = pipe_fds[1];
	ctx->is_pipe = true;
	execute_node(root, node->data.binary_op.left, ctx);
	close(pipe_fds[1]);
	ctx->out_fd = original_out_fd;
	ctx->in_fd = pipe_fds[0];
	right_side_status = execute_node(root, node->data.binary_op.right, ctx);
	close(pipe_fds[0]);
	ctx->in_fd = original_in_fd;
	ctx->out_fd = original_out_fd;
	ctx->is_pipe = original_is_pipe;
	return (right_side_status);
}

int	execute_pipeline(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
	int	pipe_fds[2];

	if (pipe(pipe_fds) == -1)
	{
		perror("pipe");
		return (1);
	}
	add_fd_to_close_list(ctx, pipe_fds[0]);
	add_fd_to_close_list(ctx, pipe_fds[1]);
	return (run_pipe_execution(root, node, ctx, pipe_fds));
}
