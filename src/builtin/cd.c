/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:13:50 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 13:53:29 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include <errno.h>
#include <linux/limits.h>
#include <stdio.h>
#include <unistd.h>

/**
 * @brief Prints a standardized 'cd' error message to stderr.
 *
 * Uses strerror(errno) to provide a specific OS error message.
 *
 * @param path The path that 'cd' failed to change to.
 * @return Always returns 1 (failure status).
 */
static int	cd_error(char *path)
{
	ft_fprintf(2, "minishell: cd: %s: %s\n", path, strerror(errno));
	return (1);
}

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
 * Gets the current directory as "OLDPWD", determines the target path,
 * changes the directory, gets the new "PWD", and updates the
 * environment variables accordingly.
 *
 * @param argv         The command's argument vector.
 * @param shell_data   Pointer to shell data (for updating env).
 * @return 0 on success, 1 on failure.
 */
int	builtin_cd(char **argv, t_shell_data *shell_data)
{
	char	old_pwd[PATH_MAX];
	char	new_pwd[PATH_MAX];
	char	*target_path;

	if (argv[1] && argv[2])
		return (ft_fprintf(2, "minishell: cd: too many arguments\n"), 1);
	if (getcwd(old_pwd, sizeof(old_pwd)) == NULL)
		return (perror("minishell: cd: getcwd"), 1);
	target_path = get_target_path(argv, shell_data);
	if (target_path == NULL)
		return (1);
	if (chdir(target_path) != 0)
		return (cd_error(target_path));
	if (getcwd(new_pwd, sizeof(new_pwd)) == NULL)
		return (perror("minishell: cd: getcwd"), 1);
	env_set(&shell_data->env_list, "OLDPWD", old_pwd);
	env_set(&shell_data->env_list, "PWD", new_pwd);
	return (0);
}
