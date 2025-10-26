/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_simple_command.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:40:12 by helin             #+#    #+#             */
/*   Updated: 2025/10/25 23:07:00 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "builtin.h"

/**
 * @brief (修正版) 执行一个 NODE_CMD
 *
 * 1. 处理重定向
 * 2. 检查是否是必须在父进程执行的 builtin (cd, export, unset, exit)
 * 3. 如果是, 并且 *不在* 管道中, 就在父进程中执行
 * 4. 否则, fork 并 (在子进程中) 执行
 *
 * @param node 必须是 NODE_CMD
 * @param ctx  执行上下文
 * @return int 0 (setup 成功), 1 (setup 失败)
 */
int execute_simple_command(t_ast_node *node, t_exec_ctx *ctx)
{
    t_simple_cmd    *cmd;
    pid_t           pid;
    int             original_fds[2] = {-1, -1};
    int             builtin_status;

    cmd = node->data.cmd_node;

    // 1. 设置此命令的 I/O 重定向 (例如 ls > file)
    //    (备份 STDIN/STDOUT 到 original_fds,
    //     打开文件并更新 ctx->in_fd/out_fd)
    if (setup_node_io(node, ctx, original_fds) != 0)
    {
        // 如果 open() 失败, restore_node_io 会 close 备份 fds
        restore_node_io(ctx, original_fds);
        return (1); // 返回 setup 失败
    }

    // 2. 检查是否是父进程 builtin
    //    (这是你的 'cd' 和 'exit' 问题的核心)
    if (!ctx->is_pipe && is_parent_builtin(cmd))
    {
        // 3. 是, 并且不在管道中 -> 在父进程中执行 (不 fork)

        // ⭐️ [BUG 1 修复]
        // 3a. 将 I/O (ctx->in_fd/out_fd) 应用到 *当前* (父) 进程
        if (apply_io_to_process(ctx) != 0)
        {
            restore_node_io(ctx, original_fds);
            return (1); // dup2 失败
        }

        // 3b. 执行 builtin
        builtin_status = exec_builtin(node, cmd->argv, ctx->shell_data);
        // ⭐️ [BUG 2 修复]
        // 3c. 更新 $?
        ctx->shell_data->exit_status = builtin_status;

        // 4. (正确) 恢复父进程的 STDIN/STDOUT
        //    (restore_node_io 也会关闭 ctx->in_fd/out_fd 和 original_fds)
        restore_node_io(ctx, original_fds);
        return (builtin_status); // Setup 成功, pid_list 为空
    }

    // 5. 否则 (是外部命令, 或在管道中) -> fork()
    pid = fork();
    if (pid == -1)
    {
        restore_node_io(ctx, original_fds); // Fork 失败, 父进程清理 FDs
        return (1); // Fork 失败
    }

    if (pid == 0)
    {
        // --- 我们在子进程中 ---

        // ⭐️ [BUG 5 修复]
        // 6. 将子进程的 I/O 设置为 ctx 中的 fds
        //    (apply_io_to_process 会 dup2 并 close ctx->in_fd/out_fd)
        if (apply_io_to_process(ctx) != 0)
            exit(1); // dup2 失败

        // ⭐️ [BUG 3 修复]
        // 7. 子进程 *必须* 关闭它继承的 备份 FDs
        close(original_fds[0]);
        close(original_fds[1]);

        // 8. (如果还在管道中, 子进程还应关闭所有其他管道 FDs)
        //    检查 execute_pipeline 是否要求我们关闭一个额外的 FD
        //    (对于 'yes' 进程, ctx->fd_to_close == pipe_fds[0])
        //    (对于 'head' 进程, ctx->fd_to_close == -1, 不执行)
        if (ctx->fd_to_close != -1) // 假设 -1 是无效/“无需关闭”的标记
        {
            close(ctx->fd_to_close);
        }
        // 9. ⭐️ [BUG 4 修复]
        //    执行 (假设 child_routine 需要 shell_data)
        child_routine(node, cmd, ctx->shell_data);

        // (child_routine 内部会 exit, 理论上不应到达这里)
        exit(1); // 备用 exit, 以防 child_routine 逻辑错误
    }
    else
    {
        // --- 我们在父进程中 ---

        // 10. (正确) 父进程恢复/清理 FDs
        //     (restore_node_io 会关闭 ctx->in_fd/out_fd 和 original_fds)
        restore_node_io(ctx, original_fds);
        
        // 11. (正确) 将子进程 pid 加入列表
        ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
        return (0); // Setup 成功
    }
}
