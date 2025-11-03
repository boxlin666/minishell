/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_heredocs_ast.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:44:31 by helin             #+#    #+#             */
/*   Updated: 2025/11/03 15:24:24 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "lexer.h"
#include "signals.h"
#include <errno.h>
#include <minishell.h>
#include <readline/readline.h>
#include <sys/types.h>
#include <sys/wait.h>

static void	heredoc_child_process(t_ast_node *ast_root, t_redir *redir,
		t_shell_data *data, int pipe_fds[2])
{
	setup_signal_heredoc();
	close(pipe_fds[0]);
	run_heredoc_loop(ast_root, pipe_fds[1], redir, data);
	if (g_signal == SIGINT)
		exit(1);
	exit(0);
}

static int	heredoc_parent_process(pid_t pid, t_redir *redir, int pipe_fds[2])
{
	int	status;
	int	wait_ret;

	status = 0;
	close(pipe_fds[1]);
	wait_ret = waitpid(pid, &status, 0);
	while (wait_ret == -1 && errno == EINTR)
		wait_ret = waitpid(pid, &status, 0);
	setup_signal_interactive();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		close(pipe_fds[0]);
		return (-1);
	}
	if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
	{
		redir->heredoc_fd = pipe_fds[0];
		return (0);
	}
	close(pipe_fds[0]);
	return (-1);
}

static int	handle_single_heredoc(t_ast_node *ast_root, t_redir *redir,
		t_shell_data *shell_data)
{
	int		pipe_fds[2];
	pid_t	pid;

	if (pipe(pipe_fds) == -1)
		return (perror("pipe"), -1);
	setup_signal_wait_heredoc();
	pid = fork();
	if (pid == -1)
	{
		close(pipe_fds[0]);
		close(pipe_fds[1]);
		return (perror("fork"), -1);
	}
	if (pid == 0)
	{
		heredoc_child_process(ast_root, redir, shell_data, pipe_fds);
	}
	return (heredoc_parent_process(pid, redir, pipe_fds));
}

static int	process_node_heredocs(t_ast_node *ast_root,
		t_ast_node *node, t_shell_data *shell_data)
{
	t_list	*current_redir_node;
	t_redir	*redir;

	if (!node || !node->redirs)
		return (0);
	current_redir_node = node->redirs;
	while (current_redir_node)
	{
		redir = (t_redir *)current_redir_node->content;
		if (redir->type == REDIR_HEREDOC)
		{
			if (redir->heredoc_fd == -1)
			{
				if (handle_single_heredoc(ast_root, redir, shell_data) != 0)
					return (1);
			}
		}
		current_redir_node = current_redir_node->next;
	}
	return (0);
}

int	prepare_heredocs_ast(t_ast_node *ast_root,
		t_ast_node *node, t_shell_data *shell_data)
{
	if (!node)
		return (0);
	if (process_node_heredocs(ast_root, node, shell_data) != 0)
		return (1);
	if (node->type == NODE_PIPE || node->type == NODE_AND
		|| node->type == NODE_OR)
	{
		if (prepare_heredocs_ast(ast_root, node->u_data.s_binary_op.left,
				shell_data) != 0)
			return (1);
		if (prepare_heredocs_ast(ast_root, node->u_data.s_binary_op.right,
				shell_data) != 0)
			return (1);
	}
	else if (node->type == NODE_GROUP)
	{
		if (prepare_heredocs_ast
			(ast_root, node->u_data.group_node, shell_data) != 0)
			return (1);
	}
	return (0);
}
