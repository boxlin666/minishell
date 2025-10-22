/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_recursive.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 15:03:37 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 15:04:23 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <stdio.h> // For perror

/*
 * 我们需要一些前向声明，因为这些函数会互相调用
 * （或者 execute_recursive 会调用它们）
 */
void	execute_recursive(t_ast_node *node, t_exec_ctx *ctx);
static void	execute_pipe(t_ast_node *node, t_exec_ctx *ctx);
static void	execute_and_or(t_ast_node *node, t_exec_ctx *ctx);
static int  execute_simple_command(t_simple_cmd *cmd, t_exec_ctx *ctx);
int         wait_for_children(t_list *pid_list);
// (我们假设 execute_simple_command 和 wait_for_children 稍后实现)


/**
 * @brief (新函数) 应用此节点上的所有重定向
 *
 * @param node 包含 t_list *redirs 的节点
 * @param ctx 包含 in_fd/out_fd 的上下文 (将被修改)
 * @param original_fds 用于保存原始 [in_fd, out_fd] 的数组
 * @return 0 成功, -1 失败 (例如: 文件打不开)
 */
static int	apply_redirections(t_ast_node *node, t_exec_ctx *ctx,
								int original_fds[2])
{
	t_list	*current;
	t_redir	*redir;
	int		fd;

	// 1. 备份当前的 in_fd 和 out_fd
	// (我们必须 dup 它们, 因为它们可能是 0 和 1,
	// 如果 dup2(fd, 0) 之后 0 被关了, 我们就丢了原始的 STDIN)
	original_fds[0] = dup(ctx->in_fd);
	original_fds[1] = dup(ctx->out_fd);
	if (original_fds[0] == -1 || original_fds[1] == -1)
		perror("dup (apply_redirections)");

	current = node->redirs;
	while (current)
	{
		redir = (t_redir *)current->content;
		fd = -1;
		if (redir->type == REDIR_INPUT || redir->type == REDIR_HEREDOC)
		{
			// (假设 heredoc 已经被预处理, filename 指向一个临时文件)
			fd = open(redir->filename, O_RDONLY);
			if (fd != -1)
				dup2(fd, ctx->in_fd); // 将 ctx->in_fd 重定向到这个文件
		}
		else if (redir->type == REDIR_OUTPUT)
		{
			fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd != -1)
				dup2(fd, ctx->out_fd); // 将 ctx->out_fd 重定向到这个文件
		}
		else if (redir->type == _REDIR_APPEND)
		{
			fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
			if (fd != -1)
				dup2(fd, ctx->out_fd); // 同上
		}

		if (fd == -1)
		{
			perror(redir->filename); // 打印 "No such file or directory"
			*ctx->last_status = 1;
			// 恢复, 因为重定向失败了
			close(original_fds[0]);
			close(original_fds[1]);
			return (-1); // 失败
		}
		// 我们可以立即关闭 fd, 因为 dup2 已经复制了文件描述符
		close(fd);
		current = current->next;
	}
	return (0); // 成功
}

/**
 * @brief (新函数) 恢复重定向前的文件描述符
 */
static void	restore_redirections(t_exec_ctx *ctx, int original_fds[2])
{
	// 1. 将 ctx->in_fd 和 ctx->out_fd 恢复到原始状态
	dup2(original_fds[0], ctx->in_fd);
	dup2(original_fds[1], ctx->out_fd);

	// 2. 关闭我们备份的 fd (它们是 dup 出来的)
	close(original_fds[0]);
	close(original_fds[1]);
}


/**
 * @brief (这就是你修改后的 execute_node)
 * * 递归执行 AST 节点, 核心功能是处理重定向和分派任务。
 * 它不再返回 int status (启动状态), 而是通过 ctx->last_status 修改状态。
 *
 * @param node 要执行的 AST 节点
 * @param ctx 携带 I/O 和状态的执行上下文
 */
void	execute_recursive(t_ast_node *node, t_exec_ctx *ctx)
{
	int		original_fds[2]; // 用于备份 [in_fd, out_fd]
	int		redir_status;

	if (node == NULL)
		return;

	// 1. "重定向三明治" - 面包(上):
	//    应用此节点上的所有重定向 (修改 ctx->in_fd/out_fd)
	redir_status = apply_redirections(node, ctx, original_fds);
	if (redir_status == -1)
	{
		// 重定向失败 (例如: 文件不存在), 恢复并停止执行此分支
		restore_redirections(ctx, original_fds);
		return;
	}

	// 2. "重定向三明治" - 馅料:
	//    根据节点类型, 递归调用或执行
	if (node->type == NODE_CMD)
	{
		// execute_simple_command 现在也必须接收 ctx
		// 我们假设它在内部处理 fork/execve/builtin
		// 并且它会把 pid 添加到 ctx->pid_list
		execute_simple_command(node->data.cmd_node, ctx);
	}
	else if (node->type == NODE_PIPE)
	{
		// (这是修改的核心, 见下面的 execute_pipe)
		execute_pipe(node, ctx);
	}
	else if (node->type == NODE_AND || node->type == NODE_OR)
	{
		// (这也是修改的核心, 见下面的 execute_and_or)
		execute_and_or(node, ctx);
	}
	else if (node->type == NODE_GROUP)
	{
		// ( ... ) 组: 直接用当前的 ctx 递归执行子节点
		execute_recursive(node->data.group_node, ctx);
	}

	// 3. "重定向三明治" - 面包(下):
	//    恢复 in_fd/out_fd, 以免影响此节点的兄弟节点 (例如在 && 之后)
	restore_redirections(ctx, original_fds);
}

/**
 * @brief (新函数) 专门处理 PIPE 逻辑
 *
 * 这取代了你之前的 flatten_pipeline 和 execute_pipeline。
 * 这种递归方式才能正确处理 (A | B) > file 这样的重定向。
 */
static void	execute_pipe(t_ast_node *node, t_exec_ctx *ctx)
{
	int			pipe_fd[2];
	t_exec_ctx	left_ctx;
	t_exec_ctx	right_ctx;
	bool		original_pipe_flag;

	if (pipe(pipe_fd) == -1)
	{
		perror("pipe");
		*ctx->last_status = 1;
		return;
	}
	original_pipe_flag = ctx->is_pipe;

	// 1. 设置左侧命令的上下文 (写入管道)
	left_ctx = *ctx; // 复制所有信息 (env, status...)
	left_ctx.is_pipe = true;
	left_ctx.out_fd = pipe_fd[1]; // 输出到管道写端
	// (left_ctx.in_fd 保持不变, 继承自 ctx->in_fd)

	// 2. 设置右侧命令的上下文 (从管道读取)
	right_ctx = *ctx;
	right_ctx.is_pipe = true;
	right_ctx.in_fd = pipe_fd[0]; // 从管道读端读取
	// (right_ctx.out_fd 保持不变, 继承自 ctx->out_fd)

	// 3. 递归执行
	// (注意: 管道的FD必须在父进程中管理)

	execute_recursive(node->data.binary_op.left, &left_ctx);
	// 父进程必须关闭写端, 否则右侧命令永远读不到 EOF
	close(pipe_fd[1]);

	execute_recursive(node->data.binary_op.right, &right_ctx);
	// 父进程关闭读端
	close(pipe_fd[0]);

	ctx->is_pipe = original_pipe_flag;
}

/**
 * @brief (新函数) 专门处理 AND / OR 逻辑
 *
 * 这基本就是你原来的逻辑, 但适配了新的 ctx。
 * 关键点: 它们是*阻塞*的, 必须*立即*等待左侧结果。
 */
static void	execute_and_or(t_ast_node *node, t_exec_ctx *ctx)
{
	t_list		*local_pid_list; // 局部 pid 列表
	t_exec_ctx	local_ctx;
	int			local_status;

	local_pid_list = NULL;

	// 1. 设置一个*局部*上下文来执行左侧
	//    我们不能污染*主* pid_list (ctx->pid_list)
	local_ctx = *ctx;
	local_ctx.pid_list = &local_pid_list;

	// 2. 执行左侧
	execute_recursive(node->data.binary_op.left, &local_ctx);

	// 3. (关键) 立即等待左侧执行完毕
	local_status = wait_for_children(local_pid_list);
	ft_lstclear(&local_pid_list, NULL);
	*ctx->last_status = local_status; // 更新主状态

	// 4. 根据状态, 决定是否执行右侧
	if ((node->type == NODE_AND && local_status == 0) ||
		(node->type == NODE_OR && local_status != 0))
	{
		// (如果执行右侧, 同样使用局部的 pid 列表)
		local_pid_list = NULL;
		local_ctx = *ctx;
		local_ctx.pid_list = &local_pid_list;

		execute_recursive(node->data.binary_op.right, &local_ctx);

		local_status = wait_for_children(local_pid_list);
		ft_lstclear(&local_pid_list, NULL);
		*ctx->last_status = local_status; // 再次更新主状态
	}
}
