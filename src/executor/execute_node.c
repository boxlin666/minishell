/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:37:56 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 17:46:16 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

int	execute_node(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
	int		setup_status;
	t_list	**original_pid_list_ptr;

	if (ctx->setup_pipe)
		return (1);
	setup_status = 0;
	if (!node)
		return (setup_status);
	original_pid_list_ptr = ctx->pid_list;
	if (node->type == NODE_CMD)
		setup_status = execute_simple_command(root, node, ctx);
	else if (node->type == NODE_PIPE)
		setup_status = execute_pipeline(root, node, ctx);
	else if (node->type == NODE_AND || node->type == NODE_OR)
		setup_status = execute_logical_op(root, node, ctx);
	else if (node->type == NODE_GROUP)
		setup_status = execute_group(root, node, ctx);
	ctx->pid_list = original_pid_list_ptr;
	return (setup_status);
}
