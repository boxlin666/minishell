/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_logical_op.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:57:50 by helin             #+#    #+#             */
/*   Updated: 2025/11/11 16:55:03 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"

static int	execute_right_branch(t_ast_node *root, t_ast_node *node,
		t_exec_ctx *ctx)
{
	int		exec_status;
	t_list	*right_pids;

	right_pids = NULL;
	ctx->pid_list = &right_pids;
	execute_node(root, node->u_data.s_binary_op.right, ctx);
	exec_status = wait_for_children(right_pids);
	ft_lstclear(&right_pids, NULL);
	ctx->shell_data->exit_status = exec_status;
	return (0);
}

int	execute_logical_op(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
	int		exec_status;
	t_list	*left_pids;

	left_pids = NULL;
	ctx->pid_list = &left_pids;
	execute_node(root, node->u_data.s_binary_op.left, ctx);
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
		execute_right_branch(root, node, ctx);
	return (0);
}
