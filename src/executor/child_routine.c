/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 21:50:45 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 21:04:29 by helin            ###   ########.fr       */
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

static void	handle_exec_error(char *path)
{
	ft_fprintf(2, "minishell: %s: %s\n", path, strerror(errno));
	free(path);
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
	return (0);
}

static char	*get_and_validate_path(t_ast_node *node, t_simple_cmd *cmd,
		t_exec_ctx *ctx)
{
	char	*path;
	int		exit_code;

	path = find_cmd_path(cmd->argv[0], ctx->shell_data->env_list);
	if (!path && (!env_get(ctx->shell_data->env_list, "PATH")
			|| env_get(ctx->shell_data->env_list, "PATH")->value[0] == 0))
	{
		ft_fprintf(2, "minishell: %s: No such file or directory\n",
			cmd->argv[0]);
		clean_up_inherited_ressource(node, ctx);
		exit(CMD_NOT_FOUND);
	}
	if (!path || ft_strcmp(cmd->argv[0], ".") == 0 || ft_strcmp(cmd->argv[0],
			"..") == 0)
	{
		ft_fprintf(2, "minishell: %s: command not found\n", cmd->argv[0]);
		free(path);
		clean_up_inherited_ressource(node, ctx);
		exit(CMD_NOT_FOUND);
	}
	exit_code = validate_path(path, cmd->argv[0]);
	if (exit_code != 0)
		handle_non_zero_exit_code(exit_code, path, node, ctx);
	return (path);
}

static void	prepare_and_execute(t_ast_node *node, t_simple_cmd *cmd,
		t_exec_ctx *ctx)
{
	char	*path;
	char	**envp;

	if (cmd->argv == NULL || cmd->argv[0] == NULL)
		exit(EXIT_SUCCESS);
	path = get_and_validate_path(node, cmd, ctx);
	envp = env_to_envp(ctx->shell_data->env_list);
	if (!envp)
	{
		free(path);
		clean_up_inherited_ressource(node, ctx);
		perror("minishell: envp allocation");
		exit(EXIT_FAILURE);
	}
	execve(path, cmd->argv, envp);
	clean_up_inherited_ressource(node, ctx);
	free_envp(envp);
	handle_exec_error(path);
}

void	child_routine(t_ast_node *node, t_simple_cmd *cmd, t_exec_ctx *ctx,
		int original_fds[2])
{
	int	status;

	if (!cmd->argv || !cmd->argv[0])
	{
		ft_lstclear(ctx->pid_list, NULL);
		free(ctx->shell_data->current_pwd);
		free_ast(node);
		free_env_list(ctx->shell_data->env_list);
		exit(0);
	}
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (is_builtin(cmd->argv[0]))
	{
		signal(SIGPIPE, SIG_IGN);
		status = exec_builtin(node, cmd->argv, ctx, original_fds);
		clean_up_inherited_ressource(node, ctx);
		exit(status);
	}
	else
	{
		signal(SIGPIPE, SIG_DFL);
		prepare_and_execute(node, cmd, ctx);
		exit(127);
	}
}
