/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_util.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 19:26:59 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 20:48:43 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include <linux/limits.h>

/**
 * @brief Provides a fallback strategy to update $PWD when getcwd() fails.
 *
 * (Revised) This function reads from the internal 'current_pwd' state,
 * constructs a new non-canonical path (e.g., "/a/b/.."), and updates
 * both the 'current_pwd' state and the environment list.
 *
 * @param shell_data    The main shell data structure.
 * @param target_path   The path that was passed to chdir.
 */
static void	update_pwd_fallback(t_shell_data *shell_data, char *target_path)
{
	char	*old_pwd;
	char	*new_pwd;
	char	*temp;

	old_pwd = shell_data->current_pwd;
	if (old_pwd == NULL)
		old_pwd = "";
	if (ft_strcmp(old_pwd, "/") == 0)
		new_pwd = ft_strjoin("/", target_path);
	else
	{
		temp = ft_strjoin(old_pwd, "/");
		if (!temp)
			return ;
		new_pwd = ft_strjoin(temp, target_path);
		free(temp);
	}
	if (!new_pwd)
		return ;
	free(shell_data->current_pwd);
	shell_data->current_pwd = new_pwd;
	env_set(&shell_data->env_list, "PWD", shell_data->current_pwd);
}

/**
 * @brief Gets the value to be used for $OLDPWD (the CWD *before* chdir).
 *
 * This function reads the internally tracked 'current_pwd' state,
 * which is the single source of truth for the current directory.
 *
 * @param shell_data    The main shell data structure.
 * @return char* A pointer to the string in 'current_pwd', or NULL
 * if the CWD state is critically missing.
 */
char	*get_old_pwd_source(t_shell_data *shell_data)
{
	if (shell_data->current_pwd)
		return (shell_data->current_pwd);
	ft_fprintf(2, "minishell: cd: critical error: CWD state is unknown\n");
	return (NULL);
}

/**
 * @brief (Helper) Updates $OLDPWD and $PWD after a successful chdir.
 *
 * This function attempts to use getcwd() for $PWD. If getcwd() succeeds,
 * it updates the internal 'current_pwd' state and $PWD env var.
 * If getcwd() fails, it uses update_pwd_fallback() to update them
 * with a logical (non-canonical) path.
 *
 * @param shell_data    The main shell data structure.
 * @param old_pwd_val   The path to be set as OLDPWD (acquired before chdir).
 * @param target_path   The path that was passed to chdir.
 * @return int          0 on success, 1 on malloc failure.
 */
int	update_env_after_cd(t_shell_data *shell_data, char *old_pwd_val,
		char *target_path)
{
	char	new_pwd_buf[PATH_MAX];

	env_set(&shell_data->env_list, "OLDPWD", old_pwd_val);
	if (getcwd(new_pwd_buf, sizeof(new_pwd_buf)) == NULL)
	{
		ft_fprintf(2, "cd: error retrieving current directory: getcwd: "
			"cannot access parent directories: No such file or directory\n");
		update_pwd_fallback(shell_data, target_path);
	}
	else
	{
		free(shell_data->current_pwd);
		shell_data->current_pwd = ft_strdup(new_pwd_buf);
		if (shell_data->current_pwd == NULL)
			return (1);
		env_set(&shell_data->env_list, "PWD", shell_data->current_pwd);
	}
	return (0);
}
