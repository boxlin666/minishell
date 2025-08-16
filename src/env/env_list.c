/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:51:57 by helin             #+#    #+#             */
/*   Updated: 2025/08/16 16:12:58 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"
#include "utils.h"
#include "xwarp.h"

t_env *env_new(char *key, char *value)
{
    t_env *node = xmalloc(sizeof(t_env));
    if (!node)
        return NULL;
    node->key = xstrdup(key);
    if(value)
        node->value = xstrdup(value);
    if (!node->key)
    {
        // ?
        xfree(node->key);
        if(node->value)
            xfree(node->value);
        xfree(node);
        return NULL;
    }
    node->next = NULL;
    node->exported = 1;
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

int env_add_back(t_env **head, char *key, char *value)
{
    t_env *new_node;
    t_env *tmp;

    if (!head) // 链表指针本身为空
        return (0);
    new_node = env_new(key, value);
    if (!new_node)
        return (0);
    if (*head == NULL) // 空链表，直接成为第一个节点
    {
        *head = new_node;
        return (1);
    }
    tmp = *head;
    while (tmp->next) // 找到最后一个节点
        tmp = tmp->next;
    tmp->next = new_node;
    return (1);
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
