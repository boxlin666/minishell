/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_group.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:59:19 by helin             #+#    #+#             */
/*   Updated: 2025/10/31 14:46:48 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "executor.h"

static int	get_subshell_status(int setup_status, t_exec_ctx *ctx,
		t_list *subshell_pid_list)
{
	int	subshell_final_status;

	if (setup_status != 0)
		subshell_final_status = setup_status;
	else if (subshell_pid_list != NULL)
		subshell_final_status = wait_for_children(subshell_pid_list);
	else
		subshell_final_status = ctx->shell_data->exit_status;
	return (subshell_final_status);
}

static void	subshell_routine(t_ast_node *root, t_ast_node *node,
		t_exec_ctx *ctx)
{
	t_list	*subshell_pid_list;
	int		subshell_final_status;
	int		setup_status;

	if (apply_io_to_process(ctx) != 0)
		exit(1);
	close_all_fds(ctx);
	ctx->open_fds = NULL;
	subshell_pid_list = NULL;
	ctx->pid_list = &subshell_pid_list;
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	signal(SIGPIPE, SIG_DFL);
	setup_status = execute_node(root, node->u_data.group_node, ctx);
	subshell_final_status = get_subshell_status(setup_status, ctx,
			subshell_pid_list);
	free_ast(root);
	free_env_list(ctx->shell_data->env_list);
	close_all_fds(ctx);
	ft_lstclear(&subshell_pid_list, NULL);
	exit(subshell_final_status);
}

int	execute_group(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
	pid_t	pid;

	if (setup_node_io(node, ctx) != 0)
		return (1);
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
		subshell_routine(root, node, ctx);
	else
	{
		ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
		return (0);
	}
	return (0);
}
