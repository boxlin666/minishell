/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 21:50:45 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 21:47:42 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "errno.h"
#include "executor.h"
#include "libft.h"
#include "utils.h"
#include <sys/stat.h>
#include <unistd.h>

int			setup_redirections(t_simple_cmd *cmd);

static void	handle_exec_error(char *path, char **argv, char **envp)
{
	ft_fprintf(2, "minishell: %s: %s\n", argv[0], strerror(errno));
	free(path);
	(void)envp;
	if (errno == ENOENT)
		exit(CMD_NOT_FOUND);
	if (errno == EACCES)
		exit(CMD_NOT_EXECUTE);
	exit(EXIT_FAILURE);
}

static int	validate_path(const char *path, const char *cmd_name)
{
	struct stat	path_stat;

	if (stat(path, &path_stat) != 0)
	{
		ft_fprintf(2, "minishell: %s: No such file or directory\n", cmd_name);
		return (127);
	}
	if (S_ISDIR(path_stat.st_mode))
	{
		ft_fprintf(2, "minishell: %s: Is a directory\n", cmd_name);
		return (126);
	}
	if (access(path, X_OK) != 0)
	{
		ft_fprintf(2, "minishell: %s: Permission denied\n", cmd_name);
		return (126);
	}
	return (0);
}

static char	*get_and_validate_path(t_ast_node *node, t_simple_cmd *cmd,
		t_shell_data *data)
{
	char	*path;
	int		exit_code;

	if (ft_strchr(cmd->argv[0], '/'))
		path = ft_strdup(cmd->argv[0]);
	else
		path = find_cmd_path(cmd->argv[0], data->env_list);
	if (!path || ft_strcmp(cmd->argv[0], ".") == 0 || ft_strcmp(cmd->argv[0],
			"..") == 0)
	{
		ft_fprintf(2, "minishell: %s: command not found\n", cmd->argv[0]);
		free_ast(node);
		free_env_list(data->env_list);
		exit(CMD_NOT_FOUND);
	}
	exit_code = validate_path(path, cmd->argv[0]);
	if (exit_code != 0)
	{
		free(path);
		free_ast(node);
		free_env_list(data->env_list);
		exit(exit_code);
	}
	return (path);
}

static void	prepare_and_execute(t_ast_node *node, t_simple_cmd *cmd,
		t_shell_data *shell_data)
{
	char	*path;
	char	**envp;

	if (cmd->argv == NULL || cmd->argv[0] == NULL)
		exit(EXIT_SUCCESS);
	path = get_and_validate_path(node, cmd, shell_data);
	envp = env_to_envp(shell_data->env_list);
	if (!envp)
	{
		free(path);
		free_ast(node);
		free_env_list(shell_data->env_list);
		perror("minishell: envp allocation");
		exit(EXIT_FAILURE);
	}
	execve(path, cmd->argv, envp);
	free_ast(node);
	free_env_list(shell_data->env_list);
	handle_exec_error(path, cmd->argv, envp);
}

void	child_routine(t_ast_node *node, t_simple_cmd *cmd, t_exec_ctx *ctx,
		int original_fds[2])
{
	int	status;

	if (!cmd->argv || !cmd->argv[0])
	{
		free_ast(node);
		free_env_list(ctx->shell_data->env_list);
		exit(0);
	}
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	signal(SIGPIPE, SIG_DFL);
	if (is_builtin(cmd->argv[0]))
	{
		status = exec_builtin(node, cmd->argv, ctx, original_fds);
		free_ast(node);
		free_env_list(ctx->shell_data->env_list);
		ft_lstclear(ctx->pid_list, NULL);
		exit(status);
	}
	else
	{
		prepare_and_execute(node, cmd, ctx->shell_data);
		exit(127);
	}
}
