/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:35:34 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 22:42:36 by helin            ###   ########.fr       */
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

static void	restore_io_context(t_exec_ctx *ctx, int original_io[3])
{
	ctx->in_fd = original_io[0];
	ctx->out_fd = original_io[1];
	ctx->is_pipe = (bool)original_io[2];
}

static int	handle_pipe_left_fail(t_exec_ctx *ctx, int pipe_fds[2],
		int original_io[3], int status)
{
	close(pipe_fds[1]);
	close(pipe_fds[0]);
	restore_io_context(ctx, original_io);
	return (status);
}

static int	run_pipe_execution(t_ast_node *root, t_ast_node *node,
		t_exec_ctx *ctx, int pipe_fds[2])
{
	int	left_side_status;
	int	right_side_status;
	int	original_io[3];

	original_io[0] = ctx->in_fd;
	original_io[1] = ctx->out_fd;
	original_io[2] = (int)ctx->is_pipe;
	ctx->out_fd = pipe_fds[1];
	ctx->is_pipe = true;
	left_side_status = execute_node(root, node->data.binary_op.left, ctx);
	if (left_side_status != 0)
	{
		return (handle_pipe_left_fail(ctx, pipe_fds, original_io,
				left_side_status));
	}
	close(pipe_fds[1]);
	ctx->out_fd = original_io[1];
	ctx->in_fd = pipe_fds[0];
	right_side_status = execute_node(root, node->data.binary_op.right, ctx);
	close(pipe_fds[0]);
	restore_io_context(ctx, original_io);
	return (right_side_status);
}

int	execute_pipeline(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
	int	pipe_fds[2];

	if (pipe(pipe_fds) == -1)
	{
		perror("pipe");
		ctx->shell_data->exit_status = 1;
		return (1);
	}
	add_fd_to_close_list(ctx, pipe_fds[0]);
	add_fd_to_close_list(ctx, pipe_fds[1]);
	return (run_pipe_execution(root, node, ctx, pipe_fds));
}
