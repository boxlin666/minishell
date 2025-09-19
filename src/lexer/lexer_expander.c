/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_expander.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 22:08:37 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/18 21:14:27 by yanzhao          ###   ########.fr       */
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
    t_segment *cur_seg_struct;
    char    *tmp_content;
    t_list *cur_seg_node;

    char    *tmp;
    char    *str;
    char    *str_expand; 

    head_token_list = token_list;
    while (token_list)
    {
        cur_token_struct = (t_token *)token_list->content;
        cur_seg_node = cur_token_struct->segments;
        str = NULL;
        while (cur_seg_node)
        {
            cur_seg_struct = (t_segment *)cur_seg_node->content;
            if (cur_seg_struct->seg_type == VAR_EXPANSION || cur_seg_struct->seg_type == D_QUOTED_VAR)
            {
                tmp_content = cur_seg_struct->content;
                tmp_content++;
                str_expand = getenv(tmp_content);
                if (str_expand)
                    tmp = ft_strjoin_expand(str, str_expand);
                else
                    tmp = ft_strjoin_expand(str, "");
            }
            else
                tmp = ft_strjoin_expand(str, cur_seg_struct->content);
            if (!tmp)
            {
                free(str);
                return (ft_lstclear(&head_token_list, delete_token), NULL);
            }
            free(str);
            str = tmp;
            cur_seg_node = cur_seg_node->next;
        }
        if (str)
            cur_token_struct->result = ft_strdup(str);
        else
            cur_token_struct->result = ft_strdup(cur_token_struct->content);
        if (!cur_token_struct->result)
        {
            free(str);
            return (ft_lstclear(&head_token_list, delete_token), NULL);
        }
        free(str);
        token_list = token_list->next;
    }
    return (head_token_list);
}
