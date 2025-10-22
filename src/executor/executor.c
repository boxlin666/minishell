/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:28:58 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 14:53:25 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "executor.h"
#include "libft.h"
#include "minishell.h"
#include "stdio.h"
#include "xwarp.h"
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

void	handle_special_signal(int status)
{
	int		term_sig;

	term_sig = WTERMSIG(status);
	if (WIFSIGNALED(status))
	{
		if (term_sig == SIGQUIT)
		{
			ft_fprintf(2, "Quit ");
			if (WCOREDUMP(status))
				ft_fprintf(2, "(core dumped)\n");
		}
		else if (term_sig == SIGINT)
			ft_fprintf(2, "\n");
	}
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
    last_status = 0; // 默认状态为 0
    // 循环收集所有子进程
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

        /* * 修正点:
         * 移除了 'if (terminated_pid == 0)' 检查。
         * 因为 waitpid(..., 0) 是阻塞调用, 它永远不会返回 0。
         */

        /*
         * 修正点:
         * 移除了 signal_msg_printed 标志。
         * 每次 wait 到一个被信号终止的进程时都检查。
         */
        if (WIFSIGNALED(status))
        {
            handle_special_signal(status);
        }

        // 如果退出的是管道中的最后一个进程, 保存它的状态
        if (terminated_pid == last_pid)
        {
            if (WIFEXITED(status))
                last_status = WEXITSTATUS(status);
            else if (WIFSIGNALED(status))
                last_status = 128 + WTERMSIG(status);
        }
    }
    return (last_status);
}

/**
 * @brief Main entry point for the AST executor.
 *
 * (已修正) 在父进程 builtin 执行后恢复交互式信号
 */
int executor(t_ast_node *ast_root, t_shell_data *shell_data)
{
    t_list  *pid_list;
    int     status;

    pid_list = NULL;
    setup_signal_non_interactive(); // 1. 设置非交互式信号处理
    if(!ast_root)
    {
        setup_signal_interactive(); // <--- (小修正) 确保空输入也恢复信号
        return (0);
    }

    // 2. 优化: 如果整个命令只是一个父进程 builtin
    if (ast_root->type == NODE_CMD
        && is_parent_builtin(ast_root->data.cmd_node))
    {
        status = exec_builtin(ast_root->data.cmd_node->argv, shell_data);
        setup_signal_interactive(); // <--- 修正点: 执行后必须恢复信号
        return (status);
    }

    // 3. 递归执行 AST 节点 (fork/pipe/execve...)
    status = execute_node(ast_root, shell_data, &pid_list);

    // 4. 检查执行器设置阶段是否出错 (例如 pipe/fork 失败)
    if (status != 0)
    {
        wait_for_children(pid_list); // 清理任何可能已创建的子进程
        ft_lstclear(&pid_list, NULL);
        setup_signal_interactive(); // <--- 修正点: 出错返回前恢复信号
        return (status); // 返回 setup 阶段的错误码 (例如 1)
    }

    // 5. Setup 成功, 等待所有子进程执行完毕
    status = wait_for_children(pid_list);

    // 6. 恢复交互式信号处理
    setup_signal_interactive();

    // 7. 清理 PID 列表 (NULL 是正确的, 因为 pid 存在 content 里)
    ft_lstclear(&pid_list, NULL);

    // 8. 返回最后一个命令的真实退出状态
    return (status);
}
