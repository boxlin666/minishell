/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globbing_expand.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/28 20:59:29 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "parser.h"
#include <dirent.h>

t_list	*convert_argv_to_list(t_list *token_list, char **argv, bool *status)
{
	t_token	*cur_token_struct;
	t_token	*token_node;
	t_list	*head;
	t_list	*new_node;
	int		i;

	head = NULL;
	i = 0;
	*status = true;
	while (argv && argv[i])
	{
		token_node = ft_calloc(1, sizeof(t_token));
		if (!token_node)
			return (*status = false,
				ft_lstclear(&head, delete_token), NULL);
		token_node->result = ft_strdup(argv[i]);
		if (!token_node->result)
			return (*status = false,
				free(token_node), ft_lstclear(&head, delete_token), NULL);
		token_node->type = WORD;
		token_node->globbing_new_token = true;
		cur_token_struct = (t_token *)token_list->content;
		token_node->before_wildcard = ft_strdup(cur_token_struct->result);
		new_node = ft_lstnew(token_node);
		if (!new_node)
			return (*status = false, free(token_node->result),
				free(token_node), ft_lstclear(&head, delete_token), NULL);
		ft_lstadd_back(&head, new_node);
		i++;
	}
	return (head);
}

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

t_list	*expand_globbing(t_list *token_list)
{
	t_glob_lists	glob_list;
	bool			status;
	int				prev_heredoc;

	glob_list.head_token_list = token_list;
	glob_list.prev = NULL;
	prev_heredoc = 0;
	while (token_list)
	{
		glob_list.next = token_list->next;
		if (should_be_expand(token_list) && !prev_heredoc)
		{
			insert_new_token_list(&glob_list, token_list, &status);
			if (status == false)
				return (ft_lstclear(&glob_list.head_token_list,
						delete_token), NULL);
			if (ft_lstsize(glob_list.new_token_list) == 0)
			{
				token_list = glob_list.next;
				continue ;
			}
			ft_lstdelone(token_list, delete_token);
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
