/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_logical_op.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:57:50 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 17:51:35 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"

static int	execute_right_branch(t_ast_node *root, t_ast_node *node,
		t_exec_ctx *ctx)
{
	int		setup_status;
	int		exec_status;
	t_list	*right_pids;

	right_pids = NULL;
	ctx->pid_list = &right_pids;
	setup_status = execute_node(root, node->u_data.s_binary_op.right, ctx);
	if (setup_status != 0)
	{
		ft_lstclear(&right_pids, NULL);
		return (setup_status);
	}
	exec_status = wait_for_children(right_pids);
	ft_lstclear(&right_pids, NULL);
	ctx->shell_data->exit_status = exec_status;
	return (0);
}

int	execute_logical_op(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
	int		exec_status;
	int		setup_status;
	t_list	*left_pids;

	left_pids = NULL;
	ctx->pid_list = &left_pids;
	setup_status = execute_node(root, node->u_data.s_binary_op.left, ctx);
	if (setup_status != 0)
		return (ft_lstclear(&left_pids, NULL), setup_status);
	if (ft_lstsize(left_pids) > 0)
	{
		exec_status = wait_for_children(left_pids);
		ft_lstclear(&left_pids, NULL);
	}
	else
		exec_status = ctx->shell_data->exit_status;
	ctx->shell_data->exit_status = exec_status;
	if ((node->type == NODE_AND && exec_status == 0) || (node->type == NODE_OR
			&& exec_status != 0))
	{
		setup_status = execute_right_branch(root, node, ctx);
		if (setup_status != 0)
			return (setup_status);
	}
	return (0);
}
