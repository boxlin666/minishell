/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_add.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 20:49:30 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 20:59:06 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"
#include "utils.h"

static t_env	*parse_env_string(char *env_str)
{
	char	*equal_sign;
	char	*key;
	char	*value;
	t_env	*new_node;

	equal_sign = ft_strchr(env_str, '=');
	if (!equal_sign)
		return (NULL);
	key = ft_substr(env_str, 0, equal_sign - env_str);
	value = ft_strdup(equal_sign + 1);
	if (!key || !value)
	{
		free(key);
		free(value);
		return (NULL);
	}
	new_node = env_new(key, value);
	free(key);
	free(value);
	return (new_node);
}

t_env	*env_from_envp(char **envp)
{
	t_env	*head;
	t_env	*last;
	t_env	*new_node;
	int		i;

	head = NULL;
	last = NULL;
	i = 0;
	while (envp[i])
	{
		new_node = parse_env_string(envp[i]);
		if (new_node)
		{
			if (!head)
				head = new_node;
			else
				last->next = new_node;
			last = new_node;
		}
		else if (ft_strchr(envp[i], '='))
			return (env_clear(&head), NULL);
		i++;
	}
	return (head);
}

int	env_add_back(t_env **head, char *key, char *value)
{
	t_env	*new_node;
	t_env	*tmp;

	if (!head)
		return (0);
	new_node = env_new(key, value);
	if (!new_node)
		return (0);
	if (*head == NULL)
	{
		*head = new_node;
		return (1);
	}
	tmp = *head;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new_node;
	return (1);
}
