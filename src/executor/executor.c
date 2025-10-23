/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:28:58 by helin             #+#    #+#             */
/*   Updated: 2025/10/23 16:56:43 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "executor.h"
#include "libft.h"
#include "minishell.h"
#include "stdio.h"
#include "xwarp.h"
#include "signals.h"
#include <errno.h>
#include <sys/types.h>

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

        // Condition 2: This is the same as `terminated_pid <= 0`, but clearer.
        // waitpid returns 0 if WNOHANG is used, but here it means no children left.
        if (terminated_pid == 0)
            break;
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
static void	init_exec_context(t_exec_ctx *ctx, t_shell_data *shell_data,
								t_list **pid_list)
{
	ctx->in_fd = STDIN_FILENO;
	ctx->out_fd = STDOUT_FILENO;
	// ctx->env_list = shell_data->env_list;
	// ctx->last_status = shell_data->last_status; // 假设 shell_data 中有 last_status
	ctx->pid_list = pid_list;
	ctx->is_pipe = false; // 顶层命令不在管道中
    ctx->shell_data = shell_data;
}

/**
 * @brief (修正版) Main entry point for the AST executor.
 *
 * 修正点:
 * 1. 移除了有 Bug 的 'parent builtin' 优化。
 * 2. 引入了 t_exec_ctx 来传递 I/O 和状态。
 * 3. 添加了在执行前处理 heredoc 的步骤。
 */
int	executor(t_ast_node *ast_root, t_shell_data *shell_data)
{
	t_list		*pid_list;
	t_exec_ctx	ctx;
	int			status;

	pid_list = NULL;
	if (!ast_root)
		return (0);

	// 1. 设置非交互式信号 (父进程在等待时忽略 SIGINT/SIGQUIT)
	setup_signal_non_interactive();

	// 2. (新步骤) 预处理所有 Heredocs
	//    必须在任何 fork 或执行之前完成
	//    如果 heredoc 被 Ctrl+C 中断, prepare_heredocs 会返回非 0 值
	status = prepare_heredocs_ast(ast_root, shell_data);
	if (status != 0)
	{
		setup_signal_interactive(); // 恢复信号
		shell_data->exit_status = status; // 通常是 1 或 130
		return (status);
	}

	// 3. (修正) 初始化执行上下文
	//    注意: 我们把 shell_data->last_status 的 *地址* 传进去
	init_exec_context(&ctx, shell_data, &pid_list);

	// 4. (修正) 递归执行 AST
	//    移除了对 parent builtin 的特殊优化, 统一由 execute_node 处理
	//    execute_node 内部会处理 fork/pipe/execve
	//    如果 setup 失败 (如 pipe() or fork() 失败), 它会返回非 0 状态
	status = execute_node(ast_root, &ctx);

	// 5. 检查执行器 *设置阶段* (setup) 是否出错
	//    (例如 fork 失败, status 会是 1)
	if (status != 0)
	{
		wait_for_children(pid_list); // 尝试清理任何可能已启动的进程
		ft_lstclear(&pid_list, NULL);
		setup_signal_interactive();
		shell_data->exit_status = status;
		return (status); // 返回 setup 阶段的错误码 (例如 1)
	}

	// 6. Setup 成功, 等待所有子进程执行完毕
	//    wait_for_children 会返回管道中最后一个命令的退出状态
	status = wait_for_children(pid_list);

	// 7. 恢复交互式信号处理
	setup_signal_interactive();
	g_signal = 0;
	// 4. Clean up the PID list to prevent memory leaks.
	ft_lstclear(&pid_list, NULL); // CRITICAL: This must be enabled.
	// 5. Return the actual final status of the command pipeline.

	// 8. 清理 PID 列表
	ft_lstclear(&pid_list, NULL);

	// 9. 更新并返回最后一个命令的真实退出状态
	shell_data->exit_status = status;
	return (status);
}
