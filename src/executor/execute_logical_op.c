/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_logical_op.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:57:50 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 17:58:29 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/**
 * @brief (新) 执行一个 NODE_AND 或 NODE_OR
 *
 * 1. 执行左侧
 * 2. *等待* 左侧执行完毕
 * 3. 根据左侧的 status, 决定是否执行右侧
 *
 * @param node 必须是 NODE_AND 或 NODE_OR
 * @param ctx  执行上下文
 * @return int 最后一个被执行的命令的退出状态
 */
int	execute_logical_op(t_ast_node *node, t_exec_ctx *ctx)
{
	int		status;
	t_list	*left_pids;
	t_list	*right_pids;

	left_pids = NULL;
	right_pids = NULL;

	// 1. 为左侧创建一个 *新的* (局部的) PID 列表
	ctx->pid_list = &left_pids;
	status = execute_node(node->data.binary_op.left, ctx);

	// 2. 如果 setup 失败 (fork/pipe 失败), status 是 1, 直接返回
	if (status != 0)
	{
		ft_lstclear(&left_pids, NULL);
		return (status);
	}

	// 3. Setup 成功, *立即等待* 左侧的所有进程
	status = wait_for_children(left_pids);
	ft_lstclear(&left_pids, NULL);

	// 4. 根据 status 决定是否执行右侧
	if ((node->type == NODE_AND && status == 0) ||
		(node->type == NODE_OR && status != 0))
	{
		// 5. 为右侧创建一个 *新的* (局部的) PID 列表
		ctx->pid_list = &right_pids;
		status = execute_node(node->data.binary_op.right, ctx);

		if (status != 0) // Setup 失败
		{
			ft_lstclear(&right_pids, NULL);
			return (status);
		}

		// 6. *立即等待* 右侧的所有进程
		status = wait_for_children(right_pids);
		ft_lstclear(&right_pids, NULL);
	}

	return (status);
}
