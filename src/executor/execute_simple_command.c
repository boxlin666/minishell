/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_simple_command.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:40:12 by helin             #+#    #+#             */
/*   Updated: 2025/10/31 14:47:57 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "executor.h"

static int	execute_parent_builtin(t_ast_node *root, t_simple_cmd *cmd,
		t_exec_ctx *ctx, int original_fds[2])
{
	int	builtin_status;

	original_fds[0] = dup(STDIN_FILENO);
	original_fds[1] = dup(STDOUT_FILENO);
	if (apply_io_to_process(ctx) != 0)
	{
		dup2(original_fds[0], STDIN_FILENO);
		dup2(original_fds[1], STDOUT_FILENO);
		close(original_fds[0]);
		close(original_fds[1]);
		return (1);
	}
	builtin_status = exec_builtin(root, cmd->argv, ctx, original_fds);
	ctx->shell_data->exit_status = builtin_status;
	dup2(original_fds[0], STDIN_FILENO);
	dup2(original_fds[1], STDOUT_FILENO);
	close(original_fds[0]);
	close(original_fds[1]);
	return (builtin_status);
}

static int	fork_and_execute(t_ast_node *root, t_simple_cmd *cmd,
		t_exec_ctx *ctx, int original_fds[2])
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
	{
		if (apply_io_to_process(ctx) != 0)
			exit(1);
		close_all_fds(ctx);
		child_routine(root, cmd, ctx, original_fds);
		exit(127);
	}
	else
	{
		ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
		return (0);
	}
}

int	execute_simple_command(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
	t_simple_cmd	*cmd;
	int				original_fds[2];

	cmd = node->u_data.cmd_node;
	original_fds[0] = -1;
	original_fds[1] = -1;
	if (setup_node_io(node, ctx) != 0)
	{
		return (1);
	}
	if (!ctx->is_pipe && is_parent_builtin(cmd))
	{
		return (execute_parent_builtin(root, cmd, ctx, original_fds));
	}
	else
	{
		return (fork_and_execute(root, cmd, ctx, original_fds));
	}
}
