/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:35:34 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 17:58:53 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

/**
 * @brief (新) 递归执行一个 NODE_PIPE
 *
 * 这是一个复杂的函数。它必须递归地设置管道。
 *
 * @param node 必须是 NODE_PIPE 类型
 * @param ctx  执行上下文
 * @return int 0 表示 setup 成功, 1 表示 pipe() 或 fork() 失败
 */
int	execute_pipeline(t_ast_node *node, t_exec_ctx *ctx)
{
	int		pipe_fds[2];
	t_exec_ctx	left_ctx;
	t_exec_ctx	right_ctx;

	if (pipe(pipe_fds) == -1)
		return (1); // Pipe 创建失败

	// 1. 拷贝上下文, 准备执行左侧 (例如 'ls')
	left_ctx = *ctx;
	left_ctx.out_fd = pipe_fds[1]; // 左侧的输出是管道的 *写* 端
	left_ctx.is_pipe = true;       // 标记它在管道中

	// 2. 拷贝上下文, 准备执行右侧 (例如 'wc')
	right_ctx = *ctx;
	right_ctx.in_fd = pipe_fds[0]; // 右侧的输入是管道的 *读* 端

	// 3. 递归执行左侧 (例如 ls > pipe_fds[1])
	//    注意: execute_node 会 fork (如果 left 是 CMD 或 GROUP)
	//    它会把 pid 加入到 *ctx->pid_list
	execute_node(node->data.binary_op.left, &left_ctx);

	// 4. 关闭父进程中不再需要的管道 *写* 端
	close(pipe_fds[1]);

	// 5. 递归执行右侧 (例如 wc < pipe_fds[0])
	//    如果 right 也是 PIPE, 这会再次调用 execute_pipeline
	//    如果 right 是 CMD, 它会 fork 并把 pid 加入列表
	execute_node(node->data.binary_op.right, &right_ctx);

	// 6. 关闭父进程中不再需要的管道 *读* 端
	close(pipe_fds[0]);

	return (0); // Setup 成功
}
