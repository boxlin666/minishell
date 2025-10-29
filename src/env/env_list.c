/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:51:57 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 20:57:04 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"
#include "utils.h"

t_env	*env_new(char *key, char *value)
{
	t_env	*node;

	node = ft_calloc(1, sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = ft_strdup(key);
	if (value)
		node->value = ft_strdup(value);
	else
		node->value = NULL;
	if (!node->key)
	{
		free(node->key);
		if (node->value)
			free(node->value);
		free(node);
		return (NULL);
	}
	node->next = NULL;
	node->exported = 1;
	return (node);
}

void	env_print(t_env *env_list)
{
	while (env_list)
	{
		if (env_list->value && *env_list->value)
		{
			ft_putstr_fd(env_list->key, 1);
			ft_putstr_fd("=", 1);
			ft_putendl_fd(env_list->value, 1);
		}
		env_list = env_list->next;
	}
}

void	env_clear(t_env **env_list)
{
	t_env	*tmp;

	while (*env_list)
	{
		tmp = *env_list;
		*env_list = (*env_list)->next;
		free(tmp->key);
		free(tmp->value);
		free(tmp);
	}
}

void	free_env_node(t_env *node)
{
	if (!node)
		return ;
	free(node->key);
	if (node->value)
		free(node->value);
	free(node);
}

void	env_remove_key(t_env **head, char *key_to_remove)
{
	t_env	*current;
	t_env	*prev;

	if (!head || !*head || !key_to_remove)
		return ;
	current = *head;
	prev = NULL;
	if (ft_strcmp(current->key, key_to_remove) == 0)
	{
		*head = current->next;
		free_env_node(current);
		return ;
	}
	while (current != NULL && ft_strcmp(current->key, key_to_remove) != 0)
	{
		prev = current;
		current = current->next;
	}
	if (current == NULL)
		return ;
	prev->next = current->next;
	free_env_node(current);
}
