/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_simple_command.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:40:12 by helin             #+#    #+#             */
/*   Updated: 2025/11/05 16:47:25 by helin            ###   ########.fr       */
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

void	close_ast_root_fds(t_ast_node *root)
{
	t_list	*redirs_list;
	t_redir	*redir_struct;

	if (!root)
		return ;
	redirs_list = root->redirs;
	while (redirs_list)
	{
		redir_struct = (t_redir *)redirs_list->content;
		if (redir_struct->type == REDIR_HEREDOC
			&& redir_struct->heredoc_fd != -1)
		{
			close(redir_struct->heredoc_fd);
			redir_struct->heredoc_fd = -1;
		}
		redirs_list = redirs_list->next;
	}
	if (root->type == NODE_GROUP)
		close_ast_root_fds(root->u_data.group_node);
	else if (root->type == NODE_PIPE || root->type == NODE_AND
		|| root->type == NODE_OR)
	{
		close_ast_root_fds(root->u_data.s_binary_op.left);
		close_ast_root_fds(root->u_data.s_binary_op.right);
	}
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
		close_ast_root_fds(root);
		child_routine(root, cmd, ctx, original_fds);
		exit(127);
	}
	else
	{
		ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
		return (0);
	}
}

/**
 * @brief Executes a simple command node (t_simple_cmd).
 *
 * This function manages I/O redirection, executes parent builtins
 * directly (if not in a pipe), or forks to execute external
 * commands or child builtins.
 *
 * @param root  The root of the AST.
 * @param node  The simple command node to execute.
 * @param ctx   The execution context, holding I/O fds and shell state.
 *
 * @return int  Returns 0 on setup success. The command's execution
 * result is stored in ctx->shell_data->exit_status.
 * Returns 1 on setup failure (e.g., I/O redirect error, fork error).
 */
int	execute_simple_command(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
	t_simple_cmd	*cmd;
	int				original_fds[2];
	int				exec_status;

	cmd = node->u_data.cmd_node;
	original_fds[0] = -1;
	original_fds[1] = -1;
	if (setup_node_io(node, ctx) != 0)
	{
		ctx->shell_data->exit_status = 1;
		return (1);
	}
	if (!ctx->is_pipe && is_parent_builtin(cmd))
	{
		exec_status = execute_parent_builtin(root, cmd, ctx, original_fds);
		ctx->shell_data->exit_status = exec_status;
		return (0);
	}
	else
	{
		return (fork_and_execute(root, cmd, ctx, original_fds));
	}
}
