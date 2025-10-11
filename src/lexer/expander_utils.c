/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 19:46:12 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/11 19:42:45 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/**
* @brief detect the special character for variable
*/
int	detect_special_var_c(char c)
{
	if (ft_isdigit(c) || c == '?' || c == '$' || c == '!'
		|| c == '#' || c == '*' || c == '@' || c == '-')
		return (1);
	return (0);
}

/**
 * @brief detect the special variable : "$0-9 $? $$ $! $# $* $@ $-"
 */
int	detect_special_var_str(char *str)
{
	if (ft_strlen(str) != 2)
		return (0);
	if (str[0] != '$')
		return (0);
	if (ft_isdigit(str[1]) || str[1] == '?' || str[1] == '$' || str[1] == '!'
		|| str[1] == '#' || str[1] == '*' || str[1] == '@'
		|| str[1] == '-')
		return (1);
	return (0);
}

/** 
* @brief measure the length of variable before expansion
*/
int	get_var_len(char *str)
{
	int	i;
	int	var_len;

	i = 0;
	var_len = 0;
	if (str[i] == '$')
	{
		var_len++;
		i++;
	}
	else
		return (0);
	if (detect_special_var_c(str[i]))
		return (++var_len);
	while (str[i])
	{
		if (!ft_isalpha(str[i]) && str[i] != '_' && !ft_isdigit(str[i]))
			break ;
		var_len++;
		i++;
	}
	return (var_len);
}

/**
* @brief update the length of str after expansion => len_str
*/
int	handle_dollar_expansion(char *str, int *i, int *len_str, int exit_code, t_shell_data *shell_data)
{
	char	*var_name;
	char	*var_content;
	char	*tmp_var;
	char	empty_str[1];
	t_env	*env_list;

	empty_str[0] = '\0';
	var_name = ft_substr(str, 0, get_var_len(str));
	if (!var_name)
		return (0);
	if (ft_strcmp(var_name, "$") == 0)
		return ((*i)++, (*len_str)++, free(var_name), 1);
	else if (ft_strcmp(var_name, "$_") == 0)
		return ((*i) += 2, free(var_name), 1);
	else if (detect_special_var_str(var_name))
	{
		if (ft_strcmp(var_name, "$?") == 0)
			(*len_str) += ft_intlen(exit_code);
		return ((*i) += 2, free(var_name), 1);
	}
	tmp_var = var_name + 1;
	env_list = env_get(shell_data->env_list, tmp_var);
	if (!env_list)
		var_content = empty_str;
	else
		var_content = env_list->value;
	if (var_content)
		(*len_str) += ft_strlen(var_content);
	(*i) += ft_strlen(var_name);
	return (free(var_name), 1);
}

/**
 * @brief measure the length of expanded str
 * this is a helper function for "expander",
 * to define the total memory to allocate for 
 * the final expansion result.
 */
int	ft_strlen_expand(char *str, int exit_code, t_shell_data *shell_data)
{
	int	len_str;
	int	i;

	i = 0;
	len_str = 0;
	while (str[i])
	{
		if (str[i] != '$')
		{
			len_str++;
			i++;
		}
		else
		{
			if (!handle_dollar_expansion(&str[i], &i, &len_str, exit_code, shell_data))
				return (-1);
		}
	}
	return (len_str);
}
