/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:08:29 by helin             #+#    #+#             */
/*   Updated: 2025/08/17 18:24:00 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "executor.h"
#include "libft.h"
#include "utils.h"
#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include "signals.h"

extern volatile sig_atomic_t g_exit_status;

static char	**split_simple(char *line)
{
	return (ft_split(line, ' '));
}

void 	exec_cmd_simple(char *line, t_env *env_list)
{
	char	*path;
	pid_t	pid;
	int status;

	if (!line || !*line)
		return ;
	char **argv = split_simple(line); // 简单分词
	if (!argv || !argv[0])
		return ;
	if (is_builtin(argv[0]))
	{
		g_exit_status = exec_builtin(argv, &env_list);
	}
	else
	{
		path = find_cmd_path(argv[0], env_list);
		if (!path)
		{
			ft_putstr_fd("minishell: command not found: ", 2);
			ft_putendl_fd(argv[0], 2);
			ft_free_split(argv);
			return ;
		}
		pid = fork();
		if (pid < 0)
		{
			perror("fork");
			free(path);
			ft_free_split(argv);
			return ;
		}
		if (pid == 0)
		{
			// 子进程执行命令
			char **envp = env_to_envp(env_list); // 你需要实现这个函数
			execve(path, argv, envp);
			perror("execve");
			ft_free_split(envp);
			free(path);
			ft_free_split(argv);
			exit(126);
		}
		else
		{
			// 父进程等待子进程结束
			waitpid(pid, &status, 0);
			// 可选：更新全局状态码
			g_exit_status = status;
		}
	}
	// free(path);
	// ft_free_split(argv);
}
