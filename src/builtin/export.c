/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:23:41 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 20:40:53 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "stdio.h"
#include "utils.h"

/*
 * 将键值对应用到环境列表。
 * 如果 'key' 已存在，则更新其 'value'（如果 'value' 不为 NULL）
 * 并将其标记为 'exported'。
 * 如果 'key' 不存在，则添加一个新的环境变量。
 */
static void	apply_export(t_shell_data *shell_data, char *key, char *value)
{
	t_env	*existing_var;

	existing_var = env_get(shell_data->env_list, key);
	if (existing_var)
	{
		if (value != NULL)
		{
			free(existing_var->value);
			existing_var->value = ft_strdup(value);
		}
		existing_var->exported = 1;
	}
	else
		env_add_back(&shell_data->env_list, key, value);
}

static void	free_key_if_allocated(char *key, char *eq_ptr)
{
	if (eq_ptr != NULL)
		free(key);
}

static int	process_export_argument(char *arg, t_shell_data *shell_data)
{
	char	*key;
	char	*value;
	char	*eq_ptr;

	eq_ptr = ft_strchr(arg, '=');
	value = NULL;
	if (eq_ptr != NULL)
	{
		key = ft_substr(arg, 0, eq_ptr - arg);
		if (!key)
			return (1);
		value = eq_ptr + 1;
	}
	else
		key = arg;
	if (!is_valid_identifier(key))
	{
		ft_fprintf(2, "minishell: export: `%s': not a valid identifier\n", arg);
		free_key_if_allocated(key, eq_ptr);
		return (1);
	}
	apply_export(shell_data, key, value);
	free_key_if_allocated(key, eq_ptr);
	return (0);
}

/*
 * The builtin export command.
 * Handles exporting variables to the environment.
 * Returns 2 for an invalid option, 1 for an invalid identifier,
	and 0 for success.
 */
int	builtin_export(char **argv, t_shell_data *shell_data)
{
	int	i;
	int	exit_status;

	i = 1;
	exit_status = 0;
	if (argv[i] == NULL)
	{
		env_print_sorted(shell_data->env_list);
		return (0);
	}
	while (argv[i])
	{
		if (argv[i][0] == '-' && argv[i][1] != '\0')
		{
			ft_fprintf(2, "minishell: export: %s: invalid option\n", argv[i]);
			return (2);
		}
		if (process_export_argument(argv[i], shell_data) != 0)
			exit_status = 1;
		i++;
	}
	return (exit_status);
}
