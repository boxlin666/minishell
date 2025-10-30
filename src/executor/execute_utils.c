/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:02:55 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 17:56:20 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

void	restore_node_io(t_exec_ctx *ctx, int original_fds[2])
{
	if (ctx->in_fd != STDIN_FILENO && ctx->in_fd != -1)
		close(ctx->in_fd);
	if (ctx->out_fd != STDOUT_FILENO && ctx->out_fd != -1)
		close(ctx->out_fd);
	ctx->in_fd = STDIN_FILENO;
	ctx->out_fd = STDOUT_FILENO;
	if (original_fds[0] != -1)
	{
		if (dup2(original_fds[0], STDIN_FILENO) == -1)
		{
			perror("minishell: fatal error restoring STDIN");
			exit(1);
		}
		close(original_fds[0]);
	}
	if (original_fds[1] != -1)
	{
		if (dup2(original_fds[1], STDOUT_FILENO) == -1)
		{
			perror("minishell: fatal error restoring STDOUT");
			exit(1);
		}
		close(original_fds[1]);
	}
}

void	handle_special_signal(int sig)
{
	if (sig == SIGQUIT)
		ft_fprintf(2, "Quit (core dumped)\n");
	else if (sig == SIGINT)
		ft_fprintf(2, "\n");
}

static void	update_last_status(int status, pid_t term_pid, pid_t last_pid,
		int *last_status)
{
	if (term_pid == last_pid)
	{
		if (WIFEXITED(status))
			*last_status = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
		{
			*last_status = 128 + WTERMSIG(status);
			handle_special_signal(WTERMSIG(status));
		}
	}
}

static pid_t	get_last_pid(t_list *pid_list)
{
	if (!pid_list)
		return (-1);
	while (pid_list->next)
		pid_list = pid_list->next;
	return ((pid_t)(long)pid_list->content);
}

int	wait_for_children(t_list *pid_list)
{
	pid_t	last_pid;
	pid_t	terminated_pid;
	int		status;
	int		last_status;

	if (!pid_list)
		return (0);
	last_pid = get_last_pid(pid_list);
	last_status = 0;
	while (1)
	{
		terminated_pid = waitpid(-1, &status, 0);
		if (terminated_pid == -1)
		{
			if (errno == EINTR)
				continue ;
			break ;
		}
		update_last_status(status, terminated_pid, last_pid, &last_status);
	}
	return (last_status);
}
