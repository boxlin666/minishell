/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:03:33 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 19:16:33 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"

/**
 * @brief Checks if a given command name is a shell builtin.
 *
 * This function performs a read-only check against a hardcoded
 * list of builtin command strings.
 *
 * @param cmd The command string to check (e.g., "echo").
 * @return 1 if the command is a builtin, 0 otherwise.
 */
int	is_builtin(const char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strcmp(cmd, "echo") || !ft_strcmp(cmd, "cd") || (!ft_strcmp(cmd,
				"pwd")) || (!ft_strcmp(cmd, "export")) || (!ft_strcmp(cmd,
				"unset")) || (!ft_strcmp(cmd, "env")) || (!ft_strcmp(cmd,
				"exit")))
		return (1);
	return (0);
}

/**
 * @brief Dispatches and executes the appropriate builtin function.
 *
 * Based on argv[0], this function routes execution to the
 * corresponding 'builtin_...' function, passing necessary context.
 *
 * @param root         The AST node (for 'exit' cleanup).
 * @param argv         The argument vector for the builtin command.
 * @param ctx          The execution context (containing shell data).
 * @param original_fds The original std_in/std_out (for 'exit' cleanup).
 * @return The exit status code of the executed builtin.
 */
int	exec_builtin(t_ast_node *root, char **argv, t_exec_ctx *ctx,
		int original_fds[2])
{
	if (!argv || !argv[0])
		return (1);
	if (!ft_strcmp(argv[0], "echo"))
		return (builtin_echo(argv));
	else if (!ft_strcmp(argv[0], "cd"))
		return (builtin_cd(argv, ctx->shell_data));
	else if (!ft_strcmp(argv[0], "pwd"))
		return (builtin_pwd(ctx->shell_data));
	else if (!ft_strcmp(argv[0], "export"))
		return (builtin_export(argv, ctx->shell_data));
	else if (!ft_strcmp(argv[0], "unset"))
		return (builtin_unset(argv, ctx->shell_data));
	else if (!ft_strcmp(argv[0], "env"))
		return (builtin_env(argv, ctx));
	else if (!ft_strcmp(argv[0], "exit"))
		return (builtin_exit(root, argv, ctx, original_fds));
	return (1);
}
