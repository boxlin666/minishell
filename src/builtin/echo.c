/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:15:15 by helin             #+#    #+#             */
/*   Updated: 2025/10/25 22:11:50 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

/**
 * @brief Checks if a given string is a valid "-n" flag.
 * @param str The string to check.
 * @return `true` if it's a valid "-n" flag, `false` otherwise.
 */
static bool	is_n_flag(const char *str)
{
	int	i;

	if (!str || str[0] != '-')
		return (false);
	i = 1;
	if (str[i] == '\0')
		return (false);
	while (str[i])
	{
		if (str[i] != 'n')
			return (false);
		i++;
	}
	return (true);
}

/**
 * @brief Builtin command: echo
 * @param argv Argument list (argv[0] is "echo")
 * @param env_list Environment variable list (not used here)
 * @return Exit status (0 for success)
 *
 * This function implements the echo command, which prints its arguments
 * to standard output, separated by spaces, followed by a newline.
 * It supports the -n option to suppress the trailing newline.
 */
int	builtin_echo(t_ast_node *node, char **argv, t_exec_ctx *ctx)
{
	int		i;
	bool	has_n_flag;

	i = 1;
	has_n_flag = false;
	while (argv[i] && is_n_flag(argv[i]))
	{
		has_n_flag = true;
		i++;
	}
	while (argv[i])
	{
		write(STDOUT_FILENO, argv[i], ft_strlen(argv[i]));
		if (argv[i + 1])
			write(STDOUT_FILENO, " ", 1);
		i++;
	}
	if (has_n_flag == false)
		write(STDOUT_FILENO, "\n", 1);
	free_ast(node);
	free_env_list(ctx->shell_data->env_list);
	ft_lstclear(ctx->pid_list, NULL);
	return (0);
}
