/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:51:57 by helin             #+#    #+#             */
/*   Updated: 2025/08/17 15:35:54 by helin            ###   ########.fr       */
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

/**
 * @brief 释放一个 t_env 节点的内存
 * @param node 要释放的节点
 * @docs 我们需要释放 key, value 和节点本身占用的内存。
 * 假设 key 和 value 是通过 strdup 或 malloc 分配的。
 */
void free_env_node(t_env *node)
{
    if(!node)
        return;
    free(node->key);
    if(node->value)
        free(node->value);
    free(node);
}

/**
 * @brief 从链表中移除指定 key 的环境变量节点
 * @param head 一个指向链表头指针的指针。使用双指针是为了能修改头指针本身。
 * @param key_to_remove 要删除的变量名 (key)。
 * @docs
 * 1. 初始化 current 和 prev 指针。
 * 2. 处理特殊情况：要删除的是头节点。
 * 3. 遍历链表查找 key。
 * 4. 如果找到，将前一个节点的 next 指向当前节点的 next，从而“跳过”当前节点。
 * 5. 释放被删除节点的内存。
 */
void env_remove_key(t_env **head, char *key_to_remove)
{
    if(!head || !*head || !key_to_remove)
        return;
    
    t_env *current = *head;
    t_env *prev = NULL;

    if(ft_strcmp(current->key, key_to_remove) == 0)
    {
        *head = current->next;
        free_env_node(current);
        return;
    }
    
    while (current != NULL && ft_strcmp(current->key, key_to_remove) != 0)
    {
        prev = current;
        current = current->next;
    }
    if(current == NULL)
    {
        return;
    }
    prev->next = current->next;
    free_env_node(current);
}
