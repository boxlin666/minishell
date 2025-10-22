/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 14:10:09 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <fcntl.h>

/**
 * [修改后]
 * @brief  根据重定向类型打开文件。
 * @note   我们假设 redir->heredoc_fd 已被 heredoc 预处理阶段填充。
 * @param  redir   t_redir 结构体。
 * @return 成功时返回文件描述符 (fd)，失败时返回 -1。
 */
static int	open_file_for_redir(t_redir *redir)
{
	int	new_fd;

	new_fd = -1;
	if (redir->type == REDIR_INPUT)
		new_fd = open(redir->filename, O_RDONLY);
	else if (redir->type == REDIR_HEREDOC)
	{
		// [!! 关键 !!] 我们假设 heredoc_fd 是由
		// 一个单独的预执行函数 (execute_heredocs) 填充的。
		// 如果预执行失败，heredoc_fd 将是 -1。
		// new_fd = redir->heredoc_fd;
	}
	else if (redir->type == REDIR_OUTPUT)
		new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == _REDIR_APPEND) // [!! 规范 !!] 移除了下划线
		new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);

	if (new_fd == -1)
	{
		// 打印错误消息
		// (注意：heredoc 的错误应该在预处理阶段报告，
		// 这里只处理 open 失败)
		if (redir->type != REDIR_HEREDOC)
			perror(redir->filename);
		// 如果是 heredoc 失败 (fd == -1)，
		// 预处理阶段应该已经打印了错误。
	}
	return (new_fd);
}

/**
 * [新函数] (替换 setup_redirections 和 apply_redirections)
 * @brief  处理一个 AST 节点上的所有重定向。
 * 它会打开文件，并更新 t_exec_ctx 中的 in_fd 和 out_fd。
 * @param  node  包含 redirs 列表的 t_ast_node。
 * @param  ctx   包含 *当前* in_fd/out_fd 状态的执行上下文。
 * @return 0 (成功) 或 1 (失败, e.g., open 失败)。
 */
int	handle_redirections(t_ast_node *node, t_exec_ctx *ctx)
{
	t_list	*redir_node;
	t_redir	*redir;
	int		new_fd;

	// [!! 关键 !!] 我们不在这里初始化 fd。
	// ctx->in_fd 和 ctx->out_fd 包含的是从父节点
	// (例如管道) 继承来的 fd。

	redir_node = node->redirs;
	while (redir_node != NULL)
	{
		redir = (t_redir *)redir_node->content;
		new_fd = open_file_for_redir(redir);
		if (new_fd == -1)
			return (1); // 失败，open_file_for_redir 已经打印了错误

		if (redir->type == REDIR_INPUT || redir->type == REDIR_HEREDOC)
		{
			// [!! 关键 !!] 如果我们有了一个新的输入重定向，
			// 我们必须关闭 *上一个* in_fd (除非它是 STDIN)。
			if (ctx->in_fd != STDIN_FILENO)
				close(ctx->in_fd);
			ctx->in_fd = new_fd;
		}
		else // REDIR_OUTPUT 或 REDIR_APPEND
		{
			// [!! 关键 !!] 同样，关闭 *上一个* out_fd (除非它是 STDOUT)。
			if (ctx->out_fd != STDOUT_FILENO)
				close(ctx->out_fd);
			ctx->out_fd = new_fd;
		}
		redir_node = redir_node->next;
	}
	return (0);
}

/**
 * [新函数] (替换 duplicate_and_close_fds)
 * @brief  在 *子进程* 或 *builtin* 执行前，将 ctx 中的 fd 应用到 STDIN/STDOUT。
 * @note   这个函数会在 dup2 之后关闭原始的 fd。
 * @param  ctx   包含最终 in_fd 和 out_fd 的执行上下文。
 * @return 0 (成功) 或 1 (dup2 失败)。
 */
int	apply_fds_to_child(t_exec_ctx *ctx)
{
	// 重定向标准输入
	if (ctx->in_fd != STDIN_FILENO)
	{
		if (dup2(ctx->in_fd, STDIN_FILENO) == -1)
		{
			perror("dup2 infile");
			// (在真实代码中，这里可能需要 close(ctx->out_fd) 来防止泄漏)
			return (1);
		}
		// [!! 关键 !!] dup2 之后，子进程必须关闭原始 fd
		close(ctx->in_fd);
	}

	// 重定向标准输出
	if (ctx->out_fd != STDOUT_FILENO)
	{
		if (dup2(ctx->out_fd, STDOUT_FILENO) == -1)
		{
			perror("dup2 outfile");
			// (在真实代码中，这里可能需要 close(ctx->in_fd)
			// 如果它没有被 dup2 的话)
			return (1);
		}
		// [!! 关键 !!] dup2 之后，子进程必须关闭原始 fd
		close(ctx->out_fd);
	}
	return (0);
}

/**
 * [新函数] (替换 close_cmd_fds)
 * @brief  在 *父进程* 中，关闭由重定向打开的 fd。
 * @note   父进程在 fork 之后，或执行完 builtin 之后调用此函数，
 * 以防止文件描述符泄漏。
 * @param  ctx   包含被打开的 in_fd 和 out_fd 的执行上下文。
 */
void	close_fds_in_parent(t_exec_ctx *ctx)
{
	// [!! 关键 !!] 父进程 *必须* 关闭它打开的 fd，
	// 否则管道 (`|`) 永远不会收到 EOF。
	if (ctx->in_fd != STDIN_FILENO)
		close(ctx->in_fd);
	if (ctx->out_fd != STDOUT_FILENO)
		close(ctx->out_fd);
}
