/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 17:56:31 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 13:55:46 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include <stdio.h>

/**
 * @brief Executes the 'env' builtin command.
 *
 * Prints the current environment list if no arguments are given.
 * Handles invalid options (e.g., 'env -a') and non-existent
 * command arguments, returning specific error codes.
 *
 * @param argv The command's argument vector.
 * @param ctx  The execution context (containing shell data).
 * @return 0 on success, 126 for invalid options, 127 for other errors.
 */
int	builtin_env(char **argv, t_exec_ctx *ctx)
{
	t_env	*cur;

	if (argv[1] == NULL)
	{
		cur = ctx->shell_data->env_list;
		while (cur)
		{
			if (cur->key)
			{
				if (cur->value)
					printf("%s=%s\n", cur->key, cur->value);
				else
					printf("%s=\n", cur->key);
			}
			cur = cur->next;
		}
		return (0);
	}
	if (argv[1][0] == '-')
		return (ft_fprintf(2, "env: invalid option -- '%c'\n", argv[1][1]),
			126);
	else
		return (ft_fprintf(2, "env: ‘%s’: No such file or directory\n",
				argv[1]), 127);
}
