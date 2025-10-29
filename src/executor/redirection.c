/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 21:47:10 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <errno.h>
#include <fcntl.h>

static int	open_file_for_redir(t_redir *redir)
{
	int	new_fd;

	new_fd = -1;
	if (redir->type == REDIR_INPUT)
		new_fd = open(redir->filename, O_RDONLY);
	else if (redir->type == REDIR_HEREDOC)
		new_fd = redir->heredoc_fd;
	else if (redir->type == REDIR_OUTPUT)
		new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == _REDIR_APPEND)
		new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (new_fd == -1)
		if (redir->type != REDIR_HEREDOC)
			ft_fprintf(2, "minishell: %s: %s\n", redir->filename,
				strerror(errno));
	return (new_fd);
}

int	setup_node_io(t_ast_node *node, t_exec_ctx *ctx)
{
	t_list	*redir_node;
	t_redir	*redir;
	int		new_fd;

	redir_node = node->redirs;
	while (redir_node != NULL)
	{
		redir = (t_redir *)redir_node->content;
		new_fd = open_file_for_redir(redir);
		if (new_fd == -1)
			return (1);
		add_fd_to_close_list(ctx, new_fd);
		if (redir->type == REDIR_INPUT || redir->type == REDIR_HEREDOC)
			ctx->in_fd = new_fd;
		else
			ctx->out_fd = new_fd;
		redir_node = redir_node->next;
	}
	return (0);
}

int	apply_io_to_process(t_exec_ctx *ctx)
{
	if (ctx->in_fd != STDIN_FILENO)
	{
		if (dup2(ctx->in_fd, STDIN_FILENO) == -1)
			return (perror("dup2 infile"), 1);
		close(ctx->in_fd);
		ctx->in_fd = STDIN_FILENO;
	}
	if (ctx->out_fd != STDOUT_FILENO)
	{
		if (dup2(ctx->out_fd, STDOUT_FILENO) == -1)
			return (perror("dup2 outfile"), 1);
		close(ctx->out_fd);
		ctx->out_fd = STDOUT_FILENO;
	}
	return (0);
}

void	restore_parent_io(int original_fds[2])
{
	if (original_fds[0] != -1)
	{
		if (dup2(original_fds[0], STDIN_FILENO) == -1)
			perror("dup2 restore_stdin");
		close(original_fds[0]);
	}
	if (original_fds[1] != -1)
	{
		if (dup2(original_fds[1], STDOUT_FILENO) == -1)
			perror("dup2 restore_stdout");
		close(original_fds[1]);
	}
}

void	close_fds_in_parent(t_exec_ctx *ctx)
{
	if (ctx->in_fd != STDIN_FILENO)
		close(ctx->in_fd);
	if (ctx->out_fd != STDOUT_FILENO)
		close(ctx->out_fd);
}
