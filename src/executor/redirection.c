/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 18:20:41 by helin            ###   ########.fr       */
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
 * @brief (修正版) (替换 handle_redirections)
 *
 * 1. 备份 STDIN/STDOUT 到 original_fds
 * 2. 遍历重定向列表, 打开文件, 并更新 ctx->in_fd 和 ctx->out_fd
 * 3. 处理 < file1 < file2 这种情况 (关闭中间的 fd)
 *
 * @param node 包含 redirs 列表的 t_ast_node。
 * @param ctx  包含 *当前* in_fd/out_fd 状态的执行上下文。
 * @param original_fds (输出参数) int[2] 数组, 用于备份 STDIN/STDOUT。
 * @return 0 (成功) 或 1 (失败, e.g., open 失败)。
 */
int setup_node_io(t_ast_node *node, t_exec_ctx *ctx, int original_fds[2])
{
    t_list  *redir_node;
    t_redir *redir;
    int     new_fd;

    // ⭐️ [设计缺陷 修复] 1. 备份原始 STDIN/STDOUT
    // 我们 dup(0) 和 dup(1) 以便稍后恢复 (特别是为父进程 builtin)
    // 即使在管道中, STDIN/STDOUT 也需要备份, 以防 dup 失败。
    original_fds[0] = dup(STDIN_FILENO);
    original_fds[1] = dup(STDOUT_FILENO);
    if (original_fds[0] == -1 || original_fds[1] == -1)
    {
        perror("dup");
        if (original_fds[0] != -1)
            close(original_fds[0]);
        return (1);
    }

    // 2. 遍历重定向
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
            // (你的逻辑是正确的) 关闭上一个 in_fd (除非它是 STDIN)
            if (ctx->in_fd != STDIN_FILENO)
                close(ctx->in_fd);
            ctx->in_fd = new_fd;
        }
        else // REDIR_OUTPUT 或 REDIR_APPEND
        {
            // (你的逻辑是正确的) 关闭上一个 out_fd (除非它是 STDOUT)
            if (ctx->out_fd != STDOUT_FILENO)
                close(ctx->out_fd);
            ctx->out_fd = new_fd;
        }
        redir_node = redir_node->next;
    }
    return (0); // 成功
}

/**
 * @brief (无需修改) (即你的 apply_fds_to_child)
 *
 * 在 *子进程* 或 *builtin* 执行前, 将 ctx 中的 fd 应用到 STDIN/STDOUT。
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
        // dup2 之后, 子进程必须关闭原始 fd
        close(ctx->in_fd);
    }
    // 重定向标准输出
    if (ctx->out_fd != STDOUT_FILENO)
    {
        if (dup2(ctx->out_fd, STDOUT_FILENO) == -1)
            return (perror("dup2 outfile"), 1);
        // dup2 之后, 子进程必须关闭原始 fd
        close(ctx->out_fd);
    }
    return (0);
}

/**
 * @brief (新函数) (为父进程 builtin 恢复 I/O)
 *
 * 在 *父进程* 执行完 *builtin* 后,
 * 将 STDIN/STDOUT 恢复到原始状态。
 *
 * @param original_fds 包含原始 STDIN/STDOUT 备份的 int[2] 数组。
 */
void    restore_parent_io(int original_fds[2])
{
    if (dup2(original_fds[0], STDIN_FILENO) == -1)
        perror("dup2 restore_stdin");
    if (dup2(original_fds[1], STDOUT_FILENO) == -1)
        perror("dup2 restore_stdout");

    // 恢复后, 关闭备份的 fds
    close(original_fds[0]);
    close(original_fds[1]);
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
