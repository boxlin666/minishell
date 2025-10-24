/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:37:56 by helin             #+#    #+#             */
/*   Updated: 2025/10/24 19:57:35 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"

/**
 * @brief (修正版) AST 执行的调度器 (Dispatcher)
 *
 * 这是核心递归函数。
 * 签名已更改为使用 t_exec_ctx。
 *
 * @param node 要执行的 AST 节点
 * @param ctx  (新) 执行上下文, 携带 I/O、env、pid_list 指针等
 * @return int
 * - 对于 CMD/PIPE/GROUP: 0 (setup 成功) 或 1 (setup 失败)
 * - 对于 AND/OR: 最后一个命令的退出状态
 */
int	execute_node(t_ast_node *node, t_exec_ctx *ctx)
{
	int		status;
	t_list	**original_pid_list_ptr; // 保存原始 pid_list 指针

	status = 0;
	if (!node)
		return (status);	
	// 保存 ctx 中原始的 pid_list 指针
	// (因为 AND/OR 会临时修改它)
	original_pid_list_ptr = ctx->pid_list;

	if (node->type == NODE_CMD)	
		status = execute_simple_command(node, ctx);
	else if (node->type == NODE_PIPE)
		status = execute_pipeline(node, ctx);
	else if (node->type == NODE_AND || node->type == NODE_OR)
		status = execute_logical_op(node, ctx);
	else if (node->type == NODE_GROUP)
		status = execute_group(node, ctx); // ⭐️ 调用新的 subshell 函数

	// 恢复原始 pid_list 指针
	ctx->pid_list = original_pid_list_ptr;
	return (status);
}
