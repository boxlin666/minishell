/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_simple_command.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:40:12 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 22:09:19 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "builtin.h"

/*
 * ==========================================================================
 * 修复后的 execute_simple_command
 * ==========================================================================
 */

/**
 * @brief (修复版) 执行一个 NODE_CMD
 *
 * 严格遵守 t_list *open_fds 方案
 *
 * @param node 必须是 NODE_CMD
 * @param ctx  执行上下文
 * @return int 0 (fork 成功或 builtin 成功), 1 (setup 失败)
 */
int execute_simple_command(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
    t_simple_cmd    *cmd;
    pid_t           pid;
    int             builtin_status;
    int             original_fds[2];

    cmd = node->data.cmd_node;
    original_fds[0] = -1;
    original_fds[1] = -1;

    // 1. 设置此命令的 I/O 重定向 (例如 ls > file)
    //    - setup_node_io 会 open 文件,
    //    - 更新 ctx->in_fd / ctx->out_fd
    //    - 并将新 FD 添加到 ctx->open_fds 列表中
    if (setup_node_io(node, ctx) != 0) // <-- 注意：签名已更改！
    {
        // 如果 open() 失败, 我们不需要清理, 因为 main executor
        // 循环会调用 close_all_fds(ctx) 来清理之前打开的 FD
        return (1); // 返回 setup 失败
    }

    // 2. 检查是否是父进程 builtin
    if (!ctx->is_pipe && is_parent_builtin(cmd))
    {
        // 3. 是, 并且不在管道中 -> 在父进程中执行 (不 fork)
        //    我们需要 *手动* 备份和恢复父进程的 STDIN/STDOUT

        original_fds[0] = dup(STDIN_FILENO);
        original_fds[1] = dup(STDOUT_FILENO);

        // 3a. 将 I/O (ctx->in_fd/out_fd) 应用到 *当前* (父) 进程
        if (apply_io_to_process(ctx) != 0)
        {
            // 如果 dup2 失败, 恢复
            dup2(original_fds[0], STDIN_FILENO);
            dup2(original_fds[1], STDOUT_FILENO);
            close(original_fds[0]);
            close(original_fds[1]);
            return (1); // dup2 失败
        }

        // 3b. 执行 builtin
        builtin_status = exec_builtin(root, cmd->argv, ctx->shell_data, original_fds);
        ctx->shell_data->exit_status = builtin_status;

        // 3c. 恢复父进程的 STDIN/STDOUT
        dup2(original_fds[0], STDIN_FILENO);
        dup2(original_fds[1], STDOUT_FILENO);

        // 3d. 关闭备份的 FD
        close(original_fds[0]);
        close(original_fds[1]);

        // 注意：由 setup_node_io 打开的 FD (例如 file 的 fd)
        // 仍然在 ctx->open_fds 列表中，它们将由 executor 主循环
        // 在最后统一关闭。这是正确的。
        return (builtin_status);
    }

    // 4. 否则 (是外部命令, 或在管道中) -> fork()
    pid = fork();
    if (pid == -1)
    {
        perror("fork");
        // Fork 失败, 父进程不需要清理 FDs，
        // executor 主循环会调用 close_all_fds(ctx)
        return (1); // Fork 失败
    }

    if (pid == 0)
    {
        // --- 我们在子进程中 (PID == 0) --- 
        // 5. 将子进程的 I/O 设置为 ctx 中的 fds (只做 dup2)
        if (apply_io_to_process(ctx) != 0)
            exit(1); // dup2 失败

        // 6. 【关键修复】
        //    关闭 *所有* 继承的 FD (所有 pipe FDs, 所有 file FDs)
        //    这会关闭 ctx->in_fd 和 ctx->out_fd (因为 dup2 已经复制了它们)
        //    这也会关闭所有其他管道的 FD (例如 ls | wc -w | wc -l 中的 f3, f4)
        close_all_fds(ctx);

        // 7. 执行命令 (外部或子进程 builtin)
        //    child_routine 内部不应该再有任何 FD 管理
        child_routine(root, cmd, ctx->shell_data, original_fds);

        // (child_routine 内部会 exit, 理论上不应到达这里)
        exit(127); // 备用 exit
    }
    else
    {
        // --- 我们在父进程中 (PID > 0) ---

        // 8. 【关键修复】
        //    *不* 调用 restore_node_io()！
        //    父进程 *必须* 保持它打开的 FDs (ctx->in_fd, ctx->out_fd)
        //    因为它们在 ctx->open_fds 列表中，将在 wait 之后被关闭。

        // 9. (正确) 将子进程 pid 加入列表
        ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
        return (0); // Setup 成功
    }
}
