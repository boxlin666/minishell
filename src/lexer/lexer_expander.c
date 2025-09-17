/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_expander.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 22:08:37 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/18 00:02:50 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

static char *ft_strjoin_expand(char *s1, char *s2)
{
    size_t  len1;
    size_t  len2;
    char    *res;

    if (!s1 && !s2)
        return (NULL);
    if (s1 && !s2)
        return (ft_strdup(s1));
    if (!s1 && s2)
        return (ft_strdup(s2));
    len1 = ft_strlen(s1);
    len2 = ft_strlen(s2);
    res = malloc(len1 + len2 + 1);
    if (!res)
        return (NULL);
    ft_memcpy(res, s1, len1);
    ft_memcpy(res + len1, s2, len2);
    res[len1 + len2] = '\0';
    return (res);
}

t_list  *expand_token_list(t_list *token_list)
{
    t_list *head_token_list;
    t_token *cur_token_struct;
//    t_list *cur_token_node;

//    t_list *head_seg_list;
    t_segment *cur_seg_struct;
    t_list *cur_seg_node;

    char *tmp;
    char *str;

    head_token_list = token_list;
    while (token_list)
    {
        cur_token_struct = (t_token *)token_list->content;
        cur_seg_node = cur_token_struct->segments;
        str = NULL;
        while (cur_seg_node)
        {
            cur_seg_struct = (t_segment *)cur_seg_node->content;
            printf("cur_seg_struct->content = %s\n", cur_seg_struct->content);
            tmp = ft_strjoin_expand(str, cur_seg_struct->content);
            free(str);
            str = tmp;
            cur_seg_node = cur_seg_node->next;
        }
        if (str)
            cur_token_struct->result = ft_strdup(str);
        else
            cur_token_struct->result = ft_strdup(cur_token_struct->content);
        token_list = token_list->next;
    }
    return (head_token_list);
}