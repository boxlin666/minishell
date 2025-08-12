/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_env.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:55:01 by helin             #+#    #+#             */
/*   Updated: 2025/08/06 16:17:19 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"

int env_set(t_env **env_list, const char *key, const char *value)
{
    t_env *existing = env_get(*env_list, key);
    if (existing)
    {
        free(existing->value);
        existing->value = ft_strdup(value);
        return 0;
    }
    t_env *new_node = env_new((char *)key, (char *)value);
    if (!new_node)
        return -1;
    new_node->next = *env_list;
    *env_list = new_node;
    return 0;
}

int env_unset(t_env **env_list, const char *key)
{
    t_env *prev = NULL;
    t_env *curr = *env_list;

    while (curr)
    {
        if (ft_strcmp(curr->key, key) == 0)
        {
            if (prev)
                prev->next = curr->next;
            else
                *env_list = curr->next;

            free(curr->key);
            free(curr->value);
            free(curr);
            return 0;
        }
        prev = curr;
        curr = curr->next;
    }
    return 1;
}

