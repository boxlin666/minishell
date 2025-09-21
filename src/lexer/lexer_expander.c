/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_expander.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 22:08:37 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/21 23:44:55 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

static	char	*ft_strjoin_expand(char *s1, char *s2)
{
	size_t	len1;
	size_t	len2;
	char	*res;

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

char	*expand_variable(t_segment *cur_seg_struct, int exit_code, int prev_heredoc)
{
	char	*str_expand;

	if ((cur_seg_struct->seg_type == VAR_EXPANSION
		|| cur_seg_struct->seg_type == D_QUOTED_VAR) && !prev_heredoc)
	{
		str_expand = expander(cur_seg_struct->content, exit_code);
		return (str_expand);
	}
	return (ft_strdup(cur_seg_struct->content));
}

char	*assemble_segments(t_list *cur_seg_node, int exit_code, int prev_heredoc)
{
	t_segment	*cur_seg_struct;
	char		*str_expand;
	char		*str;
	char		*tmp;

	str = NULL;
	while (cur_seg_node)
	{
		cur_seg_struct = (t_segment *)cur_seg_node->content;
		str_expand = expand_variable(cur_seg_struct, exit_code, prev_heredoc);
		if (!str_expand)
			return (free(str), NULL);
		tmp = ft_strjoin_expand(str, str_expand);
		if (!tmp)
			return (free(str_expand), free(str), NULL);
		free(str_expand);
		free(str);
		str = tmp;
		cur_seg_node = cur_seg_node->next;
	}
	return (str);
}	

t_list	*expand_token_list(t_list *token_list, int exit_code)
{
	t_list		*head_token_list;
	t_token		*cur_token_struct;
	char		*str;
	int		prev_heredoc;

	head_token_list = token_list;
	prev_heredoc = 0;
	while (token_list)
	{
		cur_token_struct = (t_token *)token_list->content;
		if (cur_token_struct->segments)
		{
			str = assemble_segments(cur_token_struct->segments, exit_code, prev_heredoc);
			if (!str)
				return (ft_lstclear(&head_token_list, delete_token), NULL);
			cur_token_struct->result = ft_strdup(str);
		}
		else
			cur_token_struct->result = ft_strdup(cur_token_struct->content);
		if (!cur_token_struct->result)
			return (free(str),
				ft_lstclear(&head_token_list, delete_token), NULL);
		free(str);
		token_list = token_list->next;
		if (cur_token_struct->type == HEREDOC)
			prev_heredoc = 1;
		else
			prev_heredoc = 0;
	}
	return (head_token_list);
}
