/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_group.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:59:19 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 22:43:19 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "env.h"

/**
 * @brief (修复版) 执行一个 NODE_GROUP (Subshell)
 * 严格遵守 t_list *open_fds 方案
 *
 * @param node 必须是 NODE_GROUP
 * @param ctx  执行上下文
 * @return int 0 (fork 成功), 1 (setup 失败)
 */
int execute_group(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx)
{
    pid_t   pid;

    // 1. 设置此命令的 I/O 重定向 (例如 ( ... ) > file)
    //    - setup_node_io 会 open 文件,
    //    - 更新 ctx->in_fd / ctx->out_fd
    //    - 并将新 FD 添加到 ctx->open_fds 列表中
    if (setup_node_io(node, ctx) != 0) // <-- 注意：签名已更改！
    {
        // open() 失败, executor 主循环会清理
        return (1);
    }

    // 2. Fork 子进程 (Subshell)
    pid = fork();
    if (pid == -1)
    {
        perror("fork");
        // Fork 失败, executor 主循环会清理
        return (1);
    }

    if (pid == 0)
    {
        /* ** --- 我们在子进程 (Subshell / "爸爸") 中 ---
        ** 这个子进程现在必须为它自己内部的命令 (孙子)
        ** 建立一个 *全新的*、*隔离的* 执行环境。
        */
        t_list  *subshell_pid_list;
        int     subshell_final_status;
        int     setup_status;

        // 3. 将 I/O (例如来自 > file) 应用到 *当前* (子) 进程
        if (apply_io_to_process(ctx) != 0)
            exit(1); // dup2 失败

        // 4. 【关键修复 A】
        //    关闭 *所有* 从 "爷爷" (main shell) 继承的 FD
        close_all_fds(ctx);

        // 5. 【关键修复 B】
        //    重置 FD 和 PID 列表, 为 "孙子" 们准备一个干净的上下文
        ctx->open_fds = NULL;
        subshell_pid_list = NULL;
        ctx->pid_list = &subshell_pid_list;

        // 6. Subshell 重置信号处理器
        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
        signal(SIGPIPE, SIG_DFL);

        // 7. 递归执行括号 *内部* 的 AST
        //    (这会 *重新* 填充 ctx->open_fds 和 subshell_pid_list)
        setup_status = execute_node(root, node->data.group_node, ctx);

        // 8. 获取 ( ... ) 内部的最终退出码
        if (setup_status != 0)
        {
            // ( ... ) 内部的命令 setup 失败 (例如 fork/pipe 失败)
            subshell_final_status = setup_status; // (即 1)
        }
        else if (subshell_pid_list != NULL)
        {
            // ( ... ) 内部 fork 了 "孙子" (例如 (ls | wc))
            //     等待它们, 并获取最后一个的 $?
            subshell_final_status = wait_for_children(subshell_pid_list);
        }
        else
        {
            // ( ... ) 内部没有 fork (例如 (true && false) 或 (cd /tmp))
            //     $? 必须从 ctx 中读取
            subshell_final_status = ctx->shell_data->exit_status;
        }
        free_ast(root);
        free_env_list(ctx->shell_data->env_list);
        // 9. 【关键修复 C】
        //    清理 "爸爸" (Subshell) *自己* 创建的资源

        // 9a. 清理 *内部* 命令创建的 FDs (例如 (ls | wc) 的 pipe FDs)
        close_all_fds(ctx);

        // 9b. 清理 "孙子" 的 PID 列表
        ft_lstclear(&subshell_pid_list, NULL);

        // (... 其他清理 ...)

        // 10. "爸爸" 带着 *真正* 的退出码退出
        exit(subshell_final_status);
    }
    else
    {
        /* --- 我们在父进程 ("爷爷") 中 --- */

        // 11. 【关键修复】
        //     *不* 调用 restore_node_io()！
        //     由 setup_node_io 打开的 FDs (例如 file)
        //     仍在 ctx->open_fds 列表中, 将在 wait 后被关闭。

        // 12. (正确) 将 "爸爸" (Subshell) 的 pid 加入 "爷爷" 的列表
        ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
        return (0);
    }
}
