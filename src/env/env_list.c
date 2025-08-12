/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:51:57 by helin             #+#    #+#             */
/*   Updated: 2025/08/08 16:30:14 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"
#include "utils.h"

t_env *env_new(char *key, char *value)
{
    t_env *node = malloc(sizeof(t_env));
    if (!node)
        return NULL;
    node->key = ft_strdup(key);
    node->value = ft_strdup(value);
    if (!node->key || !node->value)
    {
        // ?
        free(node->key);
        free(node->value);
        free(node);
        return NULL;
    }
    node->next = NULL;
    return node;
}

t_env *env_from_envp(char **envp)
{
    t_env *head = NULL;
    t_env *last = NULL;
    int i = 0;

    while (envp[i])
    {
        char *equal = ft_strchr(envp[i], '=');
        if (!equal)
        {
            i++;
            continue;
        }

        char *key = ft_substr(envp[i], 0, equal - envp[i]);
        char *value = ft_strdup(equal + 1);
        if (!key || !value)
        {
            free(key);
            free(value);
            env_clear(&head);
            return NULL;
        }

        t_env *new_node = env_new(key, value);
        free(key);
        free(value);
        if (!new_node)
        {
            env_clear(&head);
            return NULL;
        }

        if (!head)
            head = new_node;
        else
            last->next = new_node;
        last = new_node;
        i++;
    }
    return head;
}

char **env_to_envp(t_env *env_list)
{
    int size = 0;
    t_env *tmp = env_list;

    // 1. 计算链表大小
    while (tmp)
    {
        size++;
        tmp = tmp->next;
    }

    // 2. 分配 envp 数组
    char **envp = malloc(sizeof(char *) * (size + 1));
    if (!envp)
        return NULL;

    // 3. 填充 envp[i] = key=value
    int i = 0;
    while (env_list)
    {
        envp[i] = ft_strjoin3(env_list->key, "=", env_list->value);
        if (!envp[i])
        {
            // 清理之前成功分配的部分
            while (i > 0)
                free(envp[--i]);
            free(envp);
            return NULL;
        }
        i++;
        env_list = env_list->next;
    }

    envp[i] = NULL;
    return envp;
}

void env_print(t_env *env_list)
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

void env_clear(t_env **env_list)
{
    t_env *tmp;

    while (*env_list)
    {
        tmp = *env_list;
        *env_list = (*env_list)->next;
        free(tmp->key);
        free(tmp->value);
        free(tmp);
    }
}
