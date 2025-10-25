/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_group.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:59:19 by helin             #+#    #+#             */
/*   Updated: 2025/10/25 20:29:26 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

int execute_group(t_ast_node *node, t_exec_ctx *ctx)
{
    pid_t   pid;
    int     original_fds[2];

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
        return (1);
    }
    if (pid == 0)
    {
        /* --- 我们在子进程 (Subshell / "爸爸") 中 --- */
        t_list  *subshell_pid_list;
        int     subshell_final_status;
        int     setup_status; // 捕获 setup 状态

        subshell_pid_list = NULL;
        ctx->pid_list = &subshell_pid_list;

        if (apply_io_to_process(ctx) != 0)
            exit(1);
        close(original_fds[0]);
        close(original_fds[1]);
        if (ctx->fd_to_close != -1)
            close(ctx->fd_to_close);

        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
        signal(SIGPIPE, SIG_DFL);

        /* 3. 递归执行括号 *内部* 的 AST */
        setup_status = execute_node(node->data.group_node, ctx);

        /* 4. 【【【 关键修复 】】】 */
        if (setup_status != 0)
        {
            // ( ... ) 内部的命令 setup 失败 (例如 fork/pipe 失败)
            subshell_final_status = setup_status; // (即 1)
        }
        else if (subshell_pid_list != NULL)
        {
            // 4a. ( ... ) 内部 fork 了 "孙子" (例如 (ls | wc))
            //     等待它们, 并获取最后一个的 $?
            subshell_final_status = wait_for_children(subshell_pid_list);
        }
        else
        {
            // 4b. ( ... ) 内部没有 fork (例如 (true && false) 或 (cd /tmp))
            //     $? 必须从 ctx 中读取
            subshell_final_status = ctx->shell_data->exit_status;
        }

        /* 5. 清理 "爸爸" 自己的资源 */
        ft_lstclear(&subshell_pid_list, NULL);
        /* (... 其他清理 ...) */

        /* 6. "爸爸" 带着 *真正* 的退出码退出 */
        exit(subshell_final_status);
    }
    else
    {
        /* --- 我们在父进程 ("爷爷") 中 --- */
        restore_node_io(ctx, original_fds);
        ft_lstadd_back(ctx->pid_list, ft_lstnew((void *)(long)pid));
        return (0);
    }
}
