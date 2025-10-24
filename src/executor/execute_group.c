/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_group.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:59:19 by helin             #+#    #+#             */
/*   Updated: 2025/10/24 21:59:28 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/**
 * @brief (最终修正版) 执行一个 NODE_GROUP (subshell)
 *
 * 1. fork() 来创建 subshell 环境。
 * 2. 在父进程中:
 * a. 清理 FDs (restore_node_io)
 * b. 将 "爸爸" (subshell) 的 pid 添加到 "爷爷" (main shell) 的 pid_list
 * 3. 在子进程 ("爸爸") 中:
 * a. 【关键】创建一个 *只属于自己* 的 pid_list (subshell_pid_list)
 * b. 应用 I/O, 清理 FDs, 重置信号
 * c. 递归执行 GROUP *内部* 的 AST (node->data.group_node)
 * (execute_node 会把 "孙子" PIDs 添加到 subshell_pid_list)
 * d. 【关键】调用 wait_for_children 等待 *所有 "孙子"* 进程结束
 * e. 【关键】清理自己的 subshell_pid_list
 * f. 【关键】带着 wait_for_children 返回的 *真实退出状态* exit()
 */
int execute_group(t_ast_node *node, t_exec_ctx *ctx)
{
	pid_t	pid;
	int		original_fds[2];

	original_fds[0] = -1;
	original_fds[1] = -1;
	if (setup_node_io(node, ctx, original_fds) != 0)
	{
		restore_node_io(ctx, original_fds);
		return (1);
	}
	pid = fork();
	if (pid == -1)
	{
		restore_node_io(ctx, original_fds);
		return (1); /* fork 失败 */
	}
	if (pid == 0)
	{
		/* --- 我们在子进程 (Subshell / "爸爸") 中 --- */
		t_list	*subshell_pid_list; /* "爸爸" 自己的 PID 列表 */
		int		subshell_final_status;

		/* 1. 隔离 "爸爸" 的 PID 列表 */
		subshell_pid_list = NULL;
		/* 将 ctx 指向这个新列表，这样 execute_node 就会填充它 */
		ctx->pid_list = &subshell_pid_list;

		/* 2. 应用 I/O 和信号设置 */
		if (apply_io_to_process(ctx) != 0)
			exit(1);
		close(original_fds[0]);
		close(original_fds[1]);
		if (ctx->fd_to_close != -1)
			close(ctx->fd_to_close);
		/* (你可能还需要关闭其他从 "爷爷" 继承来的 FDs) */
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		signal(SIGPIPE, SIG_DFL);

		/* 3. 递归执行括号 *内部* 的 AST */
		execute_node(node->data.group_node, ctx);

		/* 4. 【【【修复 $? BUG (第 2 部分)】】】 */
		/* "爸爸" 必须等待它启动的所有 "孙子" (e.g., 管道中的 ls 和 wc) */
		subshell_final_status = wait_for_children(subshell_pid_list);

		/* 5. 清理 "爸爸" 自己的资源 */
		/* (注意: del_pid 应该是一个空函数或不存在，因为 PID 不是 malloc 的) */
		ft_lstclear(&subshell_pid_list, NULL);
		/* (你可能还需要在这里 free 掉其他 "爸爸" 分配的资源) */
		// free_execution_context(ctx); // ? 取决于你的设计

		/* 6. "爸爸" 带着 *真正* 的退出码退出 */
		exit(subshell_final_status);
	}
	else
	{
		/* --- 我们在父进程 ("爷爷") 中 --- */

		/* 1. 恢复 "爷爷" 的 I/O */
		restore_node_io(ctx, original_fds);

		/* 2. 将 "爸爸" 的 PID 添加到 "爷爷" 的列表中 */
		/* (注意: ctx->pid_list 仍然指向 "爷爷" 的列表, */
		/* 因为我们只在 "爸爸" 进程中修改了 ctx->pid_list 的指向) */
		ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));

		/* 3. "爷爷" 返回 0，表示 "爸爸" 进程已成功 *启动* */
		return (0);
	}
}
