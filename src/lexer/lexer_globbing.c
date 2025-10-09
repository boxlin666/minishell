/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_globbing.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/09 22:00:05 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <dirent.h>

int	ft_fnmatch(char *pattern, char *string)
{
	char	*star;
	char	*match;

	star = NULL;
	match = NULL;
	while (*string)
	{
		if (*pattern == *string)
		{
			pattern++;
			string++;
		}
		else if (*pattern == '*')
		{
			star = pattern;
			match = string;
			pattern++;
		}
		else if (star)
		{
			pattern = star + 1;
			match++;
			string = match;
		}
		else
			return (0);
	}
	while (*pattern == '*')
		pattern++;	
	if (*pattern == '\0' && *string == '\0')
		return (1);
	return (0);
}

bool	should_be_expand(t_list *token_list)
{
	t_token	*cur_token_struct;
	t_segment *seg_node;
	t_list	*seg_list;
	bool	to_expand;

	cur_token_struct = (t_token *)token_list->content;
	seg_list = cur_token_struct->segments;
	to_expand = false;	
	while (seg_list)
	{
		seg_node = (t_segment *)seg_list->content;
		if (seg_node->seg_type == WORD && ft_strchr(seg_node->content, '*'))
			to_expand = true;
		seg_list = seg_list->next;
	}
	return (to_expand);
}

t_list	*convert_argv_to_list(char **argv)
{
	t_token	*token_node;
	t_list	*head;
	t_list	*new_node;
	int		i;

	head = NULL;
	i = 0;
	while (argv[i])
	{
		token_node = ft_calloc(1, sizeof(t_token));
		token_node->result = ft_strdup(argv[i]);
		token_node->type = WORD;
		new_node = ft_lstnew(token_node);
		ft_lstadd_back(&head, new_node);
		i++;
	}
	i = 0;
	while (argv[i])
		free(argv[i++]);
	free(argv);
	return (head);
}

t_list	*create_expanded_token_list(t_list *token_list)
{
	t_token	*cur_token_struct;
	DIR	*dir;
	struct dirent *entry;	
	char	**result;
	int		i;

	cur_token_struct = (t_token *)token_list->content;
	dir = opendir(".");
	result = malloc(sizeof(char *) * 256);
	i = 0;
	if (!dir)
		return (NULL);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (ft_fnmatch(cur_token_struct->result, entry->d_name))
			result[i++] = ft_strdup(entry->d_name);
		entry = readdir(dir);
	}
	closedir(dir);
	result[i] = NULL;
	return (convert_argv_to_list(result));
}

t_list	*expand_globbing(t_list *token_list)
{
	t_list	*head_token_list;
	t_list	*prev;
	t_list	*next;
	t_list	*new_token_list;
	t_list	*tail_new_token_list;

	head_token_list = token_list;
	prev = NULL;
	while (token_list)
	{
		next = token_list->next;
		if (should_be_expand(token_list))
		{
			new_token_list = create_expanded_token_list(token_list);
			tail_new_token_list = ft_lstlast(new_token_list);
			if (!prev)
				head_token_list = new_token_list;
			else
				prev->next = new_token_list;
			if (tail_new_token_list)
				tail_new_token_list->next = next;
			delete_token(token_list->content);
			free(token_list);
			prev = tail_new_token_list;
		}
		else
			prev = token_list;
		token_list = next;
	}
	return (head_token_list);
}
