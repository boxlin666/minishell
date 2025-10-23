/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/23 20:04:47 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <fcntl.h>
#include <errno.h>

/**
 * @brief (修正) 根据重定向类型打开文件。
 *
 * @param redir t_redir 结构体。
 * @return 成功时返回文件描述符 (fd)，失败时返回 -1。
 */
static int  open_file_for_redir(t_redir *redir)
{
    int new_fd;

    new_fd = -1;
    if (redir->type == REDIR_INPUT)
        new_fd = open(redir->filename, O_RDONLY);
    else if (redir->type == REDIR_HEREDOC)
    {
        // ⭐️ [BUG 修复] 必须取消注释这一行
        // 我们假设 redir->heredoc_fd 已被预处理阶段填充。
        // 如果 heredoc 被 Ctrl+C, heredoc_fd 会是 -1, new_fd 也会是 -1,
        // 这将正确地触发错误。
        new_fd = redir->heredoc_fd;
    }
    else if (redir->type == REDIR_OUTPUT)
        new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    else if (redir->type == REDIR_APPEND) // 假设你的 enum 已修正
        new_fd = open(redir->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);

    if (new_fd == -1)
    {
        // 只在 open 失败时打印错误。
        // Heredoc 失败 (new_fd == -1) 不应打印,
        // 因为预处理阶段已处理 (或 Ctrl+C 不应打印 "Bad file descriptor")
        if (redir->type != REDIR_HEREDOC)
        {
            // (你的实现可以更健壮, 比如使用 strerror)
            ft_fprintf(2, "minishell: %s: %s\n", redir->filename, strerror(errno));
        }
    }
    return (new_fd);
}

/**
 * @brief (修正版) 备份 STDIN/STDOUT 并设置重定向
 *
 * 1. 【修复】在函数内部初始化 original_fds, 使其更健壮。
 * 2. 【修复】分步 dup(0) 和 dup(1), 并在失败时正确清理。
 * 3. 遍历重定向列表, 打开文件, 并更新 ctx->in_fd 和 ctx->out_fd
 *
 * @param node 包含 redirs 列表的 t_ast_node。
 * @param ctx  包含 *当前* in_fd/out_fd 状态的执行上下文。
 * @param original_fds (输出参数) int[2] 数组, 用于备份 STDIN/STDOUT。
 * @return 0 (成功) 或 1 (失败)。
 */
int setup_node_io(t_ast_node *node, t_exec_ctx *ctx, int original_fds[2])
{
    t_list  *redir_node;
    t_redir *redir;
    int     new_fd;

    // --- 修复 1: 内部初始化 ---
    // (这可以防止你上次在 execute_group 中忘记初始化的 bug)
    original_fds[0] = -1;
    original_fds[1] = -1;

    // --- 修复 2: 分步 dup 并正确清理 ---
    original_fds[0] = dup(STDIN_FILENO);
    if (original_fds[0] == -1)
        return (perror("dup"), 1); // 失败, 无需清理

    original_fds[1] = dup(STDOUT_FILENO);
    if (original_fds[1] == -1)
    {
        perror("dup");
        close(original_fds[0]); // 清理已成功的 dup(0)
        return (1);
    }
    // --- 修复结束 ---

    // 2. 遍历重定向 (这部分逻辑是正确的)
    redir_node = node->redirs;
    while (redir_node != NULL)
    {
        redir = (t_redir *)redir_node->content;
        new_fd = open_file_for_redir(redir);
        if (new_fd == -1)
        {
            // 打开失败, 关闭我们 dup 的备份 fd
            close(original_fds[0]);
            close(original_fds[1]);
            return (1); // 失败, open_file_for_redir 已经打印了错误
        }
        if (redir->type == REDIR_INPUT || redir->type == REDIR_HEREDOC)
        {
            if (ctx->in_fd != STDIN_FILENO)
                close(ctx->in_fd);
            ctx->in_fd = new_fd;
        }
        else // REDIR_OUTPUT 或 REDIR_APPEND
        {
            if (ctx->out_fd != STDOUT_FILENO)
                close(ctx->out_fd);
            ctx->out_fd = new_fd;
        }
        redir_node = redir_node->next;
    }
    return (0); // 成功
}

/**
 * @brief (修正版) 将 ctx 中的 fd 应用到 STDIN/STDOUT
 *
 * 1. (不变) dup2(ctx->in_fd, STDIN_FILENO)
 * 2. (不变) close(ctx->in_fd)
 * 3. 【修复】将 ctx->in_fd 重置为 STDIN_FILENO, 防止 "double close"
 *
 * @param ctx 包含最终 in_fd 和 out_fd 的执行上下文。
 * @return 0 (成功) 或 1 (dup2 失败)。
 */
int apply_io_to_process(t_exec_ctx *ctx)
{
    // 重定向标准输入
    if (ctx->in_fd != STDIN_FILENO)
    {
        if (dup2(ctx->in_fd, STDIN_FILENO) == -1)
            return (perror("dup2 infile"), 1);
        close(ctx->in_fd);

        // --- 修复: 标记 FD 已被 "消耗" ---
        // 防止 restore_node_io (通过 close_fds_in_parent)
        // 在父进程 builtin 路径中再次关闭它。
        ctx->in_fd = STDIN_FILENO;
    }

    // 重定向标准输出
    if (ctx->out_fd != STDOUT_FILENO)
    {
        if (dup2(ctx->out_fd, STDOUT_FILENO) == -1)
            return (perror("dup2 outfile"), 1);
        close(ctx->out_fd);

        // --- 修复: 标记 FD 已被 "消耗" ---
        ctx->out_fd = STDOUT_FILENO;
    }
    return (0);
}

/**
 * @brief (修正版) 恢复父进程的 STDIN/STDOUT
 *
 * 检查 FDs 是否有效 (不为 -1) 后再恢复。
 *
 * @param original_fds 包含原始 STDIN/STDOUT 备份的 int[2] 数组。
 */
void    restore_parent_io(int original_fds[2])
{
    // --- 修复 ---
    // 只有在 original_fds[0] 是一个有效备份时才恢复
    if (original_fds[0] != -1)
    {
        if (dup2(original_fds[0], STDIN_FILENO) == -1)
            perror("dup2 restore_stdin");
        close(original_fds[0]); // 恢复后立即关闭备份
    }

    // --- 修复 ---
    // 只有在 original_fds[1] 是一个有效备份时才恢复
    if (original_fds[1] != -1)
    {
        if (dup2(original_fds[1], STDOUT_FILENO) == -1)
            perror("dup2 restore_stdout");
        close(original_fds[1]); // 恢复后立即关闭备份
    }
}

/**
 * @brief (无需修改) (即你的 close_fds_in_parent)
 *
 * 在 *父进程* 中, 关闭由 *重定向打开的* fd。
 *
 * @param ctx 包含被打开的 in_fd 和 out_fd 的执行上下文。
 */
void    close_fds_in_parent(t_exec_ctx *ctx)
{
    // 父进程 *必须* 关闭它打开的 fd,
    // 尤其是管道的读/写端, 否则管道 (`|`) 永远不会收到 EOF。
    if (ctx->in_fd != STDIN_FILENO)
        close(ctx->in_fd);
    if (ctx->out_fd != STDOUT_FILENO)
        close(ctx->out_fd);
}
