/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:28:58 by helin             #+#    #+#             */
/*   Updated: 2025/11/03 14:44:54 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "executor.h"
#include "libft.h"
#include "minishell.h"
#include "signals.h"
#include "stdio.h"
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

int	is_parent_builtin(t_simple_cmd *cmd_node)
{
	const char	*cmd_name;
	const char	*builtins[] = {"cd", "export", "unset", "exit", NULL};
	int			i;

	if (!cmd_node || !cmd_node->argv || !cmd_node->argv[0])
		return (0);
	cmd_name = cmd_node->argv[0];
	i = 0;
	while (builtins[i])
	{
		if (ft_strcmp(cmd_name, builtins[i]) == 0)
			return (1);
		i++;
	}
	return (0);
}

static void	init_exec_context(t_exec_ctx *ctx, t_shell_data *shell_data,
		t_list **pid_list)
{
	ft_bzero(ctx, sizeof(t_exec_ctx));
	ctx->in_fd = STDIN_FILENO;
	ctx->out_fd = STDOUT_FILENO;
	ctx->pid_list = pid_list;
	ctx->is_pipe = false;
	ctx->shell_data = shell_data;
}

static int	finalize_execution(t_exec_ctx *ctx, t_shell_data *data,
		int setup_status)
{
	int	exec_status;

	if (setup_status != 0)
	{
		wait_for_children(*ctx->pid_list);
		data->exit_status = setup_status;
	}
	else if (*ctx->pid_list != NULL)
	{
		exec_status = wait_for_children(*ctx->pid_list);
		data->exit_status = exec_status;
	}
	if (data->is_interactive)
		setup_signal_interactive();
	g_signal = 0;
	close_all_fds(ctx);
	ft_lstclear(ctx->pid_list, NULL);
	return (data->exit_status);
}

int	executor(t_ast_node *ast_root, t_ast_node *node, t_shell_data *shell_data)
{
	t_list		*pid_list;
	t_exec_ctx	ctx;
	int			setup_status;

	pid_list = NULL;
	if (!ast_root)
		return (0);
	setup_signal_non_interactive();
	setup_status = prepare_heredocs_ast(ast_root, node, shell_data);
	if (setup_status != 0)
	{
		if (shell_data->is_interactive)
			setup_signal_interactive();
		return (shell_data->exit_status);
	}
	init_exec_context(&ctx, shell_data, &pid_list);
	setup_status = execute_node(ast_root, node, &ctx);
	return (finalize_execution(&ctx, shell_data, setup_status));
}
