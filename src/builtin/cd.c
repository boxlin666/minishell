/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:13:50 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 20:49:30 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include <errno.h>
#include <stdio.h>
#include <unistd.h>

/**
 * @brief Determines the target directory path for 'cd'.
 *
 * Handles special cases: no argument or "~" (maps to HOME),
 * and "-" (maps to OLDPWD). If OLDPWD is used, it prints
 * the path to stdout.
 *
 * @param argv         The command's argument vector.
 * @param shell_data   Pointer to shell data (for env list).
 * @return The target path string, or NULL on error (e.g., HOME not set).
 */
static char	*get_target_path(char **argv, t_shell_data *shell_data)
{
	t_env	*env_var;

	if (argv[1] == NULL || ft_strcmp(argv[1], "~") == 0)
	{
		env_var = env_get(shell_data->env_list, "HOME");
		if (env_var == NULL || env_var->value == NULL)
		{
			ft_fprintf(2, "minishell: cd: HOME not set\n");
			return (NULL);
		}
		return (env_var->value);
	}
	if (ft_strcmp(argv[1], "-") == 0)
	{
		env_var = env_get(shell_data->env_list, "OLDPWD");
		if (env_var == NULL || env_var->value == NULL)
		{
			ft_fprintf(2, "minishell: cd: OLDPWD not set\n");
			return (NULL);
		}
		ft_putendl_fd(env_var->value, 1);
		return (env_var->value);
	}
	return (argv[1]);
}

/**
 * @brief Executes the 'cd' (change directory) builtin command.
 *
 * Implements logic to correctly handle $PWD and $OLDPWD, even
 * when getcwd() fails after a successful chdir.
 *
 * @param argv          The command arguments (argv[1] is the target path).
 * @param shell_data    The main shell data structure.
 * @return int          Returns 0 on success, 1 on failure (e.g., chdir
 * failed, too many args, or get_old_pwd_source failed).
 */
int	builtin_cd(char **argv, t_shell_data *shell_data)
{
	char	*old_pwd_val;
	char	*target_path;

	if (argv[1] && argv[2])
		return (ft_fprintf(2, "minishell: cd: too many arguments\n"), 1);
	old_pwd_val = get_old_pwd_source(shell_data);
	if (old_pwd_val == NULL)
		return (1);
	target_path = get_target_path(argv, shell_data);
	if (target_path == NULL)
		return (1);
	if (chdir(target_path) != 0)
		return (ft_fprintf(2, "minishell: cd: %s: %s\n", target_path,
				strerror(errno)), 1);
	return (update_env_after_cd(shell_data, old_pwd_val, target_path));
}
