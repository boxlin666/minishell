/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_logical_op.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:57:50 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 22:11:58 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/**
 * @brief (修正版) 同步执行 NODE_AND (&&) 或 NODE_OR (||)
 *
 * 1. 执行左侧
 * 2. *等待* 左侧执行完毕
 * 3. ⭐️【修复】将左侧的真实退出码存入 ctx->shell_data->exit_status
 * 4. 根据左侧的 status, 决定是否执行右侧
 * 5. (如果执行) *等待* 右侧执行完毕
 * 6. ⭐️【修复】将右侧的真实退出码存入 ctx->shell_data->exit_status
 * 7. ⭐️【修复】返回 0 (Setup 成功), 因为 $? 已经通过 ctx 传递
 *
 * @param node 必须是 NODE_AND 或 NODE_OR
 * @param ctx  执行上下文
 * @return int 0 (Setup 成功) 或 1 (Setup 失败)
 */
int execute_logical_op(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
    int     exec_status;  // 存储 *执行* 退出码 (0, 1, 127)
    int     setup_status; // 存储 *Setup* 状态 (0, 1)
    t_list  *left_pids;
    t_list  *right_pids;

    left_pids = NULL;
    right_pids = NULL;

    // 1. 为左侧创建 *新的* (局部的) PID 列表
    ctx->pid_list = &left_pids;
    setup_status = execute_node(root, node->data.binary_op.left, ctx);

    // 2. 如果 setup 失败 (fork/pipe 失败), status 是 1, 直接返回
    if (setup_status != 0)
    {
        ft_lstclear(&left_pids, NULL);
        return (setup_status); // 返回 1 (Setup 失败)
    }

    // 3. Setup 成功, *立即等待* 左侧的所有进程
    exec_status = wait_for_children(left_pids);
    ft_lstclear(&left_pids, NULL);

    // 4. ⭐️【【【关键修复 1】】】⭐️
    //    将左侧的 *执行* 状态更新到全局 $?
    ctx->shell_data->exit_status = exec_status;

    // 5. 根据 *执行* 状态决定是否执行右侧
    if ((node->type == NODE_AND && exec_status == 0) ||
        (node->type == NODE_OR && exec_status != 0))
    {
        // 6. 为右侧创建一个 *新的* (局部的) PID 列表
        ctx->pid_list = &right_pids;
        setup_status = execute_node(root, node->data.binary_op.right, ctx);

        if (setup_status != 0) // Setup 失败
        {
            ft_lstclear(&right_pids, NULL);
            return (setup_status); // 返回 1 (Setup 失败)
        }

        // 7. *立即等待* 右侧的所有进程
        exec_status = wait_for_children(right_pids);
        ft_lstclear(&right_pids, NULL);

        // 8. ⭐️【【【关键修复 2】】】⭐️
        //    将右侧的 *执行* 状态更新到全局 $?
        ctx->shell_data->exit_status = exec_status;
    }

    // 9. ⭐️【【【关键修复 3】】】⭐️
    //    逻辑操作的 *Setup* 已经成功。
    //    真正的 *Execution* 状态 (exec_status) 已经保存在 ctx 中。
    //    因此我们返回 0 (Setup 成功)。
    return (0);
}
