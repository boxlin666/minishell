/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_group.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:59:19 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 17:59:27 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/**
 * @brief (新) 执行一个 NODE_GROUP (subshell)
 *
 * 1. fork() 来创建 subshell 环境。
 * 2. 在子进程中:
 * a. 设置此 GROUP 节点上的 I/O (例如 (cmd) > file)
 * b. 递归执行 GROUP *内部* 的 AST (node->data.group_node)
 * c. 带着内部 AST 的退出状态 exit()
 * 3. 在父进程中:
 * a. 将子进程的 pid 添加到 pid_list
 *
 * @param node 必须是 NODE_GROUP 类型
 * @param ctx  执行上下文
 * @return int 0 表示 fork 成功, 1 表示 fork 失败
 */
int	execute_group(t_ast_node *node, t_exec_ctx *ctx)
{
	pid_t	pid;
	int		status;
	int		original_fds[2];

	pid = fork();
	if (pid == -1)
		return (1); // Fork 失败
	if (pid == 0)
	{
		// --- 我们在子进程 (Subshell) 中 ---

		// 1. 设置这个 GROUP 节点的 I/O (例如 (ls | wc) > file)
		//    这会修改 ctx->in_fd 和 ctx->out_fd
		if (setup_node_io(node, ctx, original_fds) != 0)
			exit(1); // I/O 重定向失败

		// 2. 递归执行括号 *内部* 的 AST
		status = execute_node(node->data.group_node, ctx);

		// 3. (不需要 restore_node_io, 因为我们马上要 exit)

		// 4. 子进程退出, 退出状态是括号内最后一个命令的状态
		exit(status);
	}
	else
	{
		// --- 我们在父进程中 ---
		// 将 subshell 的 pid 加入列表
		ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
		// 返回 0 (setup 成功)
		// 父进程 *不* 等待, 等待是 executor() 主函数的工作
		return (0);
	}
}
