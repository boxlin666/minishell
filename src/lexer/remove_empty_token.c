/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_empty_token.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 22:08:37 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/28 21:32:37 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"
#include "minishell.h"

bool	is_redir_token(t_list *token_list)
{
	t_token	*cur_token_struct;

	if (!token_list)
		return (false);
	cur_token_struct = (t_token *)token_list->content;
	if (cur_token_struct->type == REDIR_IN
		|| cur_token_struct->type == REDIR_OUT
		|| cur_token_struct->type == REDIR_APPEND
		|| cur_token_struct->type == HEREDOC)
		return (true);
	return (false);
}

bool	is_space_string(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != ' ')
			return (false);
		i++;
	}
	return (true);
}

bool	is_empty_token(t_list *token_list, t_list *prev)
{
	t_token		*cur_token_struct;
	t_list		*segment_list;
	t_segment	*seg_struct;

	if (is_redir_token(prev))
		return (false);
	cur_token_struct = (t_token *)token_list->content;
	if (!cur_token_struct->segments)
		return (false);
	segment_list = cur_token_struct->segments;
	if (ft_lstsize(segment_list) > 1)
		return (false);
	seg_struct = (t_segment *)segment_list->content;
	if (seg_struct->seg_type == VAR_EXPANSION
		&& (!ft_strcmp(cur_token_struct->result, "")
			|| is_space_string(cur_token_struct->result)))
		return (true);
	return (false);
}

t_list	*remove_empty_token(t_list *token_list)
{
	t_list	*head_token_list;
	t_list	*prev;
	t_list	*cur;
	t_list	*next;

	head_token_list = token_list;
	prev = NULL;
	cur = token_list;
	while (cur)
	{
		next = cur->next;
		if (is_empty_token(cur, prev) == true)
		{
			if (!prev)
				head_token_list = next;
			else
				prev->next = next;
			ft_lstdelone(cur, delete_token);
		}
		else
			prev = cur;
		cur = next;
	}
	return (head_token_list);
}
