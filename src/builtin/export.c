/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:23:41 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 21:20:27 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "stdio.h"
#include "utils.h"

/**
* @brief Applies a key-value pair to the environment list.
*
* If 'key' exists, its 'value' is updated (if 'value' is not NULL)
* and it is marked as 'exported'.
* If 'key' does not exist, a new environment variable is added.
*
* @param shell_data The main shell data struct containing the env list.
* @param key        The variable key to export.
* @param value      The value to assign (can be NULL).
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

/**
* @brief Frees the 'key' pointer only if it was allocated by ft_substr.
*
* This is determined by checking if 'eq_ptr' was non-NULL.
*
* @param key    The key string pointer (which may or may not be allocated).
* @param eq_ptr A pointer to the '=' char, or NULL if no '=' was found.
*/
static void	free_key_if_allocated(char *key, char *eq_ptr)
{
	if (eq_ptr != NULL)
		free(key);
}

/**
* @brief Processes a single argument string for the 'export' command.
*
* Parses the "KEY=value" or "KEY" format, validates the identifier,
* and applies the change to the environment list.
*
* @param arg          The argument string (e.g., "USER=test").
* @param shell_data   The main shell data struct.
* @return 0 on success, 1 on failure (e.g., invalid identifier).
*/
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

/**
* @brief Executes the 'export' builtin command.
*
* Handles exporting variables to the environment. If no arguments are
* given, it prints the sorted environment.
*
* @param argv         The command's argument vector.
* @param shell_data   The main shell data struct.
* @return 0 on success, 1 if any identifier was invalid, 2 for an
* invalid option.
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
