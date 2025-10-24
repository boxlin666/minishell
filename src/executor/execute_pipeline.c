/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:35:34 by helin             #+#    #+#             */
/*   Updated: 2025/10/24 19:49:32 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

int execute_pipeline(t_ast_node *node, t_exec_ctx *ctx)
{
    int         pipe_fds[2];
    int         right_side_status;
    t_exec_ctx  left_ctx;
    t_exec_ctx  right_ctx;

    if (pipe(pipe_fds) == -1)
        return (1); // Pipe 创建失败

    // 1. 准备左侧 (例如 'yes')
    left_ctx = *ctx;
    left_ctx.out_fd = pipe_fds[1]; // 左侧的输出是管道的 *写* 端
    left_ctx.is_pipe = true;

    // --- 【关键修复】---
    // 告诉左侧子进程, 它必须关闭管道的 *读* 端 (pipe_fds[0])
    left_ctx.fd_to_close = pipe_fds[0];

    // 2. 准备右侧 (例如 'wc')
    right_ctx = *ctx;
    right_ctx.in_fd = pipe_fds[0]; // 右侧的输入是管道的 *读* 端

    // 右侧子进程不需要额外关闭 FD, 因为父进程会帮它
    // 在 fork 之前就关掉 pipe_fds[1]。
    // 为安全起见, 设为 -1 (或一个无效值)
    right_ctx.fd_to_close = -1;

    // (注意: 你的原始 ctx 可能也有一个 fd_to_close,
    //  所以 left_ctx 和 right_ctx 应该 *继承* 它,
    //  但这会使设计复杂化。对于管道, 这样设置是可行的。)


    // 3. 递归执行左侧 (yes > pipe_fds[1])
    //    子进程会继承 pipe_fds[0] 和 pipe_fds[1]
    execute_node(node->data.binary_op.left, &left_ctx);
    // 4. 关闭父进程中不再需要的管道 *写* 端
    //    这可以防止右侧子进程继承它
    close(pipe_fds[1]);
    
    // 5. 递归执行右侧 (wc < pipe_fds[0])
    //    子进程只会继承 pipe_fds[0]
    right_side_status = execute_node(node->data.binary_op.right, &right_ctx);
    // 6. 关闭父进程中不再需要的管道 *读* 端
    close(pipe_fds[0]);
    return (right_side_status); // Setup 成功
}
