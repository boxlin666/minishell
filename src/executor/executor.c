/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:28:58 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 18:15:14 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "executor.h"
#include "libft.h"
#include "minishell.h"
#include "stdio.h"
#include "signals.h"
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
/**
 * @brief Checks if a command is a builtin that must run in the parent process.
 *
 * This function checks the command name against a predefined list of builtins
 * that modify the shell's own state (e.g., working directory, environment).
 *
 * @param cmd_node The command node containing the arguments.
 * @return Returns 1 (true) if it's a parent-level builtin, 0 (false) otherwise.
 */
int	is_parent_builtin(t_simple_cmd *cmd_node)
{
	const char	*cmd_name;
	const char	*builtins[] = {"cd", "export", "unset", "exit", NULL};
	int			i;

	if (!cmd_node || !cmd_node->argv || !cmd_node->argv[0])
		return (0);
	cmd_name = cmd_node->argv[0];
	i = 0;
	while (builtins[i])
	{
		if (ft_strcmp(cmd_name, builtins[i]) == 0)
			return (1);
		i++;
	}
	return (0);
}

static pid_t	get_last_pid(t_list *pid_list)
{
	if (!pid_list)
		return (-1);
	while (pid_list->next)
		pid_list = pid_list->next;
	return ((pid_t)(long)pid_list->content);
}

//void	handle_special_signal(int status)
void	handle_special_signal(int sig)
{
	if (sig == SIGQUIT)
		ft_fprintf(2, "(core dumped)\n");
	else if (sig == SIGINT)
		ft_fprintf(2, "\n");
}

/**
 * @brief Waits for all child processes to terminate and returns the status
 * of the last command in the pipeline.
 *
 * This function robustly handles interruptions by signals (EINTR).
 *
 * @param pid_list A list containing the PIDs of all child processes.
 * @return The exit status of the last command.
 */
/**
 * @brief Waits for all child processes to terminate and returns the status
 * of the last command in the pipeline.
 *
 * (已修正) 移除了无效的 `terminated_pid == 0` 检查
 * (已修正) 移除了 `signal_msg_printed` 标志，以匹配 bash 行为
 */
int wait_for_children(t_list *pid_list)
{
    pid_t   last_pid;
    pid_t   terminated_pid;
    int     status;
    int     last_status;

    if (!pid_list)
        return (0);
    last_pid = get_last_pid(pid_list);
    last_status = 0;
	//signal_msg_printed = false;
    // The main loop to reap all child processes.
    while (1)
    {
        terminated_pid = waitpid(-1, &status, 0);

        // Condition 1: 发生错误
        if (terminated_pid == -1)
        {
            // 如果被信号中断, 继续等待
            if (errno == EINTR)
                continue;
            // 如果是 ECHILD (没有子进程了), 正常跳出循环
            break;
        }

       // If the terminated process is the last one in the pipeline,
        // we extract its status code.
        if (terminated_pid == last_pid)
        {
            if (WIFEXITED(status))
                last_status = WEXITSTATUS(status);
            else if (WIFSIGNALED(status))
			{
			    last_status = 128 + WTERMSIG(status);
				handle_special_signal(WTERMSIG(status));
			}
        }
    }
    return (last_status);
}

/**
 * @brief (新函数) 初始化执行上下文 (t_exec_ctx)。
 *
 * 这个函数设置了执行开始时的
 * 默认状态。
 *
 * @param ctx        要被初始化的上下文结构体
 * @param shell_data 主 shell 数据 (用于 env 和 $?)
 * @param pid_list   指向 pid 列表的指针
 */
static void init_exec_context(t_exec_ctx *ctx, t_shell_data *shell_data,
                                t_list **pid_list)
{
    // --- 【关键修复】 ---
    // 你想清零的是 ctx *指向* 的内存, 而不是 ctx 指针变量本身
    // 所以你应该传递 ctx, 而不是 &ctx
    ft_bzero(ctx, sizeof(t_exec_ctx));

    // 现在 ctx 指向的内存被清零了, ctx 本身还是一个有效指针
    // (bzero 已经将 in_fd 设为 0)
    ctx->in_fd = STDIN_FILENO;
    ctx->out_fd = STDOUT_FILENO; // 必须将 out_fd 设为 1

    ctx->pid_list = pid_list;
    ctx->is_pipe = false; // 顶层命令不在管道中
    ctx->shell_data = shell_data;
    // ctx->open_fds 已经被 bzero 设为 NULL, 这是正确的
}

/**
 * @brief (修正版) Main entry point for the AST executor.
 *
 * 修正点:
 * 1. (你的) 移除了重复的 ft_lstclear 调用。
 * 2. (我的) 修复了对 $? (exit_status) 的错误覆盖。
 * 3. (我的) 增加了最终的 FDs 清理。
 */
int executor(t_ast_node *ast_root, t_ast_node *node, t_shell_data *shell_data)
{
    t_list      *pid_list;
    t_exec_ctx  ctx;
    int         setup_status; // 明确命名为 "setup_status"

    pid_list = NULL;
    if (!ast_root)
        return (0);

    // 1. 设置非交互式信号
    setup_signal_non_interactive();

    // 2. 预处理 Heredocs
    setup_status = prepare_heredocs_ast(ast_root, shell_data);
    if (setup_status != 0)
    {
        if (shell_data->is_interactive)
            setup_signal_interactive();
        return (shell_data->exit_status); // 返回 $?
    }

    // 3. 初始化执行上下文
    init_exec_context(&ctx, shell_data, &pid_list);

    // 4. 递归执行 AST
    setup_status = execute_node(ast_root, node, &ctx);

    // 5. 检查 setup 是否出错 (例如 fork/pipe 失败)
    if (setup_status != 0)
    {
        wait_for_children(pid_list); // 尝试清理已 fork 的进程

        // --- 【关键修复 A】 ---
        // 即使 setup 失败, 也必须清理已打开的 FDs
        close_all_fds(&ctx);

        ft_lstclear(&pid_list, NULL);
        if (shell_data->is_interactive)
            setup_signal_interactive();
        shell_data->exit_status = setup_status; // $? = 1 (Setup 失败)
        return (shell_data->exit_status);
    }

    // 6. Setup 成功, 检查是否 *真的* 有子进程需要等待
    if (pid_list != NULL)
    {
        // 只有在 fork 了进程 (管道/外部命令/子shell) 的情况下,
        // 才调用 wait_for_children 并用其结果更新 $?
        int exec_status = wait_for_children(pid_list);
        shell_data->exit_status = exec_status;
    }
    // (你对 else (pid_list == NULL) 的处理逻辑是正确的)

    // 7. 恢复交互式信号处理
    if (shell_data->is_interactive)
        setup_signal_interactive();
    g_signal = 0;

    // --- 【关键修复 B】 ---
    // 8. 清理父进程打开的所有 FDs (pipes, files)
    //    这必须在 wait 之后, 在清理 pid_list 之前
    close_all_fds(&ctx);

    // 9. 清理 PID 列表
    ft_lstclear(&pid_list, NULL);
    // 10. 返回 *最终* 的 $?
    return (shell_data->exit_status);
}
