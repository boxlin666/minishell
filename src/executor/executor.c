/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:08:29 by helin             #+#    #+#             */
/*   Updated: 2025/08/08 16:44:03 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include "libft.h"
#include "executor.h"
#include "utils.h"

static char **split_simple(char *line)
{
    return ft_split(line, ' ');
}

void exec_cmd_simple(char *line, t_env *env_list)
{
    if (!line || !*line)
        return;

    char **argv = split_simple(line); // 简单分词
    if (!argv || !argv[0])
        return;

    char *path = find_cmd_path(argv[0], env_list);
    if (!path)
    {
        ft_putstr_fd("minishell: command not found: ", 2);
        ft_putendl_fd(argv[0], 2);
        ft_free_split(argv);
        return;
    }
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork");
        free(path);
        ft_free_split(argv);
        return;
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
        int status;
        waitpid(pid, &status, 0);
        // 可选：更新全局状态码
    }

    // free(path);
    // ft_free_split(argv);
}
