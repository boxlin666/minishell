/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_single_command.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:40:12 by helin             #+#    #+#             */
/*   Updated: 2025/10/13 18:27:52 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "builtin.h"
/**
 * @brief Executes a single t_simple_cmd node.
 * It handles forking and executing both built-ins (in a child for pipelines)
 * and external commands. Note: Built-ins that must modify the parent shell
 * (like cd, exit, export) are handled separately before this function is called.
 * @param cmd The command to execute.
 * @param shell_data The main shell data structure.
 * @param pid_list A list to store the PID of the new child process.
 * @return Returns 0 on success in the parent, 1 on critical failure (like fork).
 */
int execute_simple_command(t_simple_cmd *cmd, t_shell_data *shell_data, t_list **pid_list)
{
    pid_t   pid;
    t_list  *new_node;

    // If the command is empty (e.g., just redirections like '> file'),
    // the redirections are handled, but there's nothing to execute.
    if (!cmd || !cmd->argv || !cmd->argv[0] )
    {
        // 初始化 infile 和 outfile，因为 apply_redirections 依赖它们
		cmd->infile = STDIN_FILENO;
		cmd->outfile = STDOUT_FILENO;

		// 调用 apply_redirections 来实现文件创建/截断/追加的副作用
		if (apply_redirections(cmd) != 0)
		{
			// 如果 open() 失败，apply_redirections 会返回错误
			// 我们需要确保关闭所有可能已成功打开的fd
			close_cmd_fds(cmd);
			// 返回错误码，以便更新 $?
			return (1);
		}

		// 关键步骤：我们只想要 open() 的副作用，不想要保持文件打开。
		// 所以在成功应用重定向后，立即关闭刚刚打开的文件描述符。
		close_cmd_fds(cmd);

		return (0); // 成功处理
    }
    pid = fork();
    if (pid == -1)
    {
        perror("minishell: fork");
        return (1); // ERROR
    }
    if (pid == 0)
    {
        // --- Child Process ---
        setup_signal_child();
        child_routine(cmd, shell_data);
    }

    // --- Parent Process ---
    // The parent's job is to record the child's PID and continue.

    // Create a new list node to store the child's PID.
    // The cast `(void *)(long)pid` is a common technique to store an integer
    // in a `void*` pointer without needing to allocate memory for it.
    new_node = ft_lstnew((void *)(long)pid);
    if (!new_node)
    {
        // If malloc fails, we are in a critical state.
        perror("minishell: malloc");
        // It's good practice to kill the orphaned child process we just created.
        kill(pid, SIGKILL);
        return (1); // ERROR
    }
    // Add the new node to the back of our PID list. This list will be used
    // later to wait for all child processes in a pipeline to complete.
    ft_lstadd_back(pid_list, new_node);
    return (0); // SUCCESS in parent
}
