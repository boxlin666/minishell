/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_group.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:59:19 by helin             #+#    #+#             */
/*   Updated: 2025/10/23 20:18:04 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/**
 * @brief (最终修正版) 执行一个 NODE_GROUP (subshell)
 *
 * 1. fork() 来创建 subshell 环境。
 * 2. 在子进程中:
 * a. 设置并应用 I/O
 * b. 清理所有继承的 FDs (fd_to_close, original_fds)
 * c. 重置信号
 * d. 递归执行 GROUP *内部* 的 AST (node->data.group_node)
 * e. 【关键修复】带着 *内部 AST 的真实退出状态* exit()
 * 3. 在父进程中:
 * a. 清理 FDs (restore_node_io)
 * b. 将子进程的 pid 添加到 pid_list
 */
int execute_group(t_ast_node *node, t_exec_ctx *ctx)
{
    pid_t   pid;
    //int     status; // 不再需要这个 'status' 变量
    int     original_fds[2];

    // 初始化 FDs, 防止 'Bad file descriptor' (你已经做了, 很好)
    original_fds[0] = -1;
    original_fds[1] = -1;

    // 1. 在 fork 之前准备 I/O
    if (setup_node_io(node, ctx, original_fds) != 0)
    {
        restore_node_io(ctx, original_fds);
        return (1);
    }

    pid = fork();
    if (pid == -1)
    {
        restore_node_io(ctx, original_fds);
        return (1);
    }
    if (pid == 0)
    {
        // --- 我们在子进程 (Subshell) 中 ---

        // (这里是所有 FD 修复, 假设你都加了...)
        if (apply_io_to_process(ctx) != 0)
            exit(1);
        close(original_fds[0]);
        close(original_fds[1]);
        if (ctx->fd_to_close != -1)
            close(ctx->fd_to_close);
        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
        signal(SIGPIPE, SIG_DFL);

        // 5. 递归执行括号 *内部* 的 AST
        //    (execute_node 返回 setup 状态, 但会更新 ctx->shell_data->exit_status)
        execute_node(node->data.group_node, ctx);

        // 6. --- 【【【修复 $? BUG】】】 ---
        //    子进程必须用 *真正* 的退出码退出
        exit(ctx->shell_data->exit_status);
    }
    else
    {
        // --- 我们在父进程中 ---
        restore_node_io(ctx, original_fds);
        ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
        return (0); // 返回 0 (setup 成功)
    }
}
