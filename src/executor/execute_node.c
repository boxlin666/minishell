/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:37:56 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 22:14:01 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"

/**
 * @brief (修正版注释) AST 执行的调度器 (Dispatcher)
 *
 * 这是核心递归函数。
 * 它调度执行不同类型的 AST 节点。
 *
 * 【【【 关键设计原则 】】】
 * * 1. 本函数 (以及它调用的所有 execute_* 子函数) 的返回值 *只* 表示
 * "Setup 状态":
 * - 0: Setup 成功 (例如: fork, pipe, dup2 均成功)
 * - 1: Setup 失败 (例如: fork 失败, pipe 失败, 内存分配失败)
 *
 * 2. *命令* 的 "Execution 状态" (即用户关心的 $?, 例如 0, 1, 127)
 * *绝不* 作为返回值。
 * 它 *只* 通过写入 ctx->shell_data->exit_status 来传递。
 *
 * @param node 要执行的 AST 节点
 * @param ctx  执行上下文, 携带 I/O、env、pid_list 指针等
 * @return int 0 (Setup 成功) 或 1 (Setup 失败)
 */
int execute_node(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
    int     setup_status; // 明确命名: 这只是 setup 状态
    t_list  **original_pid_list_ptr; // 保存原始 pid_list 指针

    setup_status = 0;
    if (!node)
        return (setup_status);

    // 保存 ctx 中原始的 pid_list 指针
    // (因为 AND/OR 会在递归调用 execute_node 之前临时修改它)
    original_pid_list_ptr = ctx->pid_list;

    if (node->type == NODE_CMD)
        setup_status = execute_simple_command(root, node, ctx);
    else if (node->type == NODE_PIPE)
        setup_status = execute_pipeline(root, node, ctx);
    else if (node->type == NODE_AND || node->type == NODE_OR)
        setup_status = execute_logical_op(root, node, ctx);
    else if (node->type == NODE_GROUP)
        setup_status = execute_group(root, node, ctx);
    // ... 其他节点类型 ...

    // 恢复原始 pid_list 指针, 供兄弟节点或父节点使用
    ctx->pid_list = original_pid_list_ptr;

    // 返回 setup 状态
    return (setup_status);
}
