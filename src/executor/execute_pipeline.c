/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:35:34 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 22:11:06 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

/**
 * @brief  (你必须实现) 将一个 FD 添加到上下文的“待关闭列表”中
 * @param  ctx:   执行上下文
 * @param  fd:    要添加的 FD
 * @note   这个函数会为 fd 分配内存
 */
void    add_fd_to_close_list(t_exec_ctx *ctx, int fd)
{
    int     *fd_ptr;
    t_list  *new_node;

    if (fd < 0) // 不追踪无效的 FD
        return;
    // 你需要处理 malloc 失败！
    fd_ptr = (int *)malloc(sizeof(int));
    if (!fd_ptr)
        exit(ENOMEM); // 或者其他错误处理
    *fd_ptr = fd;
    new_node = ft_lstnew(fd_ptr);
    if (!new_node)
    {
        free(fd_ptr);
        exit(ENOMEM); // 或者其他错误处理
    }
    ft_lstadd_front(&(ctx->open_fds), new_node);
}

/**
 * @brief (修复版) 执行一个 NODE_PIPE
 *
 * 彻底修复内存泄漏的逻辑：
 * 1. 只有一个 `ctx`，我们不创建 left_ctx 或 right_ctx 副本。
 * 2. `pipe()` 创建的 FDs 被添加到 *唯一的* `ctx->open_fds` 列表中。
 * 3. 我们在递归调用 `execute_node` *之前*，手动修改 `ctx->in_fd` 和 `ctx->out_fd`。
 * 4. 我们在递归调用 *之后*，手动将它们恢复。
 */
int execute_pipeline(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
    int         pipe_fds[2];
    int         right_side_status;
    int         original_in_fd;
    int         original_out_fd;
    bool        original_is_pipe; // 也需要备份 is_pipe 状态

    if (pipe(pipe_fds) == -1)
    {
        perror("pipe");
        return (1); // Pipe 创建失败
    }

    // 1. 【修复】
    //    将 FD 添加到 *唯一的、真实的* `ctx->open_fds` 列表中
    add_fd_to_close_list(ctx, pipe_fds[0]);
    add_fd_to_close_list(ctx, pipe_fds[1]);

    // 2. 备份 *当前* 的 I/O 状态
    original_in_fd = ctx->in_fd;
    original_out_fd = ctx->out_fd;
    original_is_pipe = ctx->is_pipe; // 备份

    // 3. 修改 *当前* 上下文以执行 *左侧*
    ctx->out_fd = pipe_fds[1]; // 左侧输出到管道
    ctx->is_pipe = true;       // 现在我们在管道中了

    execute_node(root, node->data.binary_op.left, ctx);

    // 4. 父进程关闭写端 (防止右侧挂起)
    //    (它仍然在 open_fds 列表中, 会在最后被 close_all_fds 再次关闭, 这是安全的)
    close(pipe_fds[1]);

    // 5. 恢复 *out_fd*, 修改 *in_fd* 以执行 *右侧*
    ctx->out_fd = original_out_fd; // 恢复
    ctx->in_fd = pipe_fds[0];      // 右侧从管道读取
    // (ctx->is_pipe 保持 true)

    right_side_status = execute_node(root, node->data.binary_op.right, ctx);

    // 6. 父进程关闭读端
    close(pipe_fds[0]);

    // 7. 恢复 *所有* I/O 状态, 以便返回到上一层
    ctx->in_fd = original_in_fd;
    ctx->out_fd = original_out_fd;
    ctx->is_pipe = original_is_pipe; // 恢复

    // 8. 返回
    //    `ctx->open_fds` 现在包含了 pipe_fds[0] 和 pipe_fds[1]。
    //    它们将在 `executor` 函数的末尾被 `close_all_fds(&ctx)`
    //    连同其他所有 FDs 一起被正确关闭和释放。
    return (right_side_status);
}
