/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globbing_expand.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/11/04 19:05:10 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "parser.h"
#include <dirent.h>

t_list	*create_expanded_token_list(t_list *token_list, bool *status)
{
	t_token	*cur_token_struct;
	t_list	*new_token_list;
	char	**result;

	cur_token_struct = (t_token *)token_list->content;
	result = read_files_to_array(cur_token_struct, status);
	if (*status == false)
		return (NULL);
	new_token_list = convert_argv_to_list(token_list, result, status);
	free_result(result);
	if (*status == false)
		return (NULL);
	return (new_token_list);
}

void	insert_new_token_list(t_glob_lists *glob_list, t_list *token_list,
		bool *status)
{
	glob_list->new_token_list = create_expanded_token_list(token_list, status);
	if (*status == false)
		return ;
	if (ft_lstsize(glob_list->new_token_list) == 0)
	{
		*status = true;
		return ;
	}
	glob_list->tail_new_token_list = ft_lstlast(glob_list->new_token_list);
	if (!glob_list->prev)
		glob_list->head_token_list = glob_list->new_token_list;
	else
		glob_list->prev->next = glob_list->new_token_list;
	if (glob_list->tail_new_token_list)
		glob_list->tail_new_token_list->next = glob_list->next;
	glob_list->prev = glob_list->tail_new_token_list;
}

bool	process_globbing_token(t_glob_lists *glob_list, t_list *token_list)
{
	bool	status;

	status = true;
	insert_new_token_list(glob_list, token_list, &status);
	if (status == false)
	{
		ft_lstclear(&glob_list->head_token_list, delete_token);
		return (false);
	}
	if (ft_lstsize(glob_list->new_token_list) == 0)
	{
		return (true);
	}
	ft_lstdelone(token_list, delete_token);
	return (true);
}

t_list	*expand_globbing(t_list *token_list)
{
	t_glob_lists	glob_list;
	int				prev_heredoc;

	glob_list.head_token_list = token_list;
	glob_list.prev = NULL;
	prev_heredoc = 0;
	while (token_list)
	{
		glob_list.next = token_list->next;
		if (should_be_expand(token_list) && !prev_heredoc)
		{
			if (!process_globbing_token(&glob_list, token_list))
				return (NULL);
			if (ft_lstsize(glob_list.new_token_list) == 0)
				glob_list.prev = token_list;
		}
		else
			glob_list.prev = token_list;
		token_list = glob_list.next;
		if (glob_list.prev && peek_token_type(glob_list.prev) == HEREDOC)
			prev_heredoc = 1;
		else
			prev_heredoc = 0;
	}
	return (glob_list.head_token_list);
}
