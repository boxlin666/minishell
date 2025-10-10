/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_globbing.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/10 18:53:45 by yanzhao          ###   ########.fr       */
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

t_list	*convert_argv_to_list(char **argv, bool *status)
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
		if (!token_node)
			return (status = false, NULL);
		token_node->result = ft_strdup(argv[i]);
		if (!token_node->result)
			return (status = false, free(token_node), NULL);
		token_node->type = WORD;
		new_node = ft_lstnew(token_node);
		if (!new_node)
			return (status = false, free(token_node->result), free(token_node), NULL);
		ft_lstadd_back(&head, new_node);
		i++;
	}
	return (head);
}

int	count_nbr_file(t_token *cur_token_struct)
{
	DIR	*dir;
	struct dirent *entry;
	int	nbr_file;

	nbr_file = 0;
	dir = opendir(".");
	if (!dir)
		return (closedir(dir), -1);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (entry->d_name[0] == '.' && cur_token_struct->result[0] != '.')
		{
			entry = readdir(dir);
			continue ;
		}
		if (ft_fnmatch(cur_token_struct->result, entry->d_name))
			nbr_file++;
		entry = readdir(dir);
	}
	closedir(dir);
	return (nbr_file);
}

void	sort_result(char **result)
{
	int	i;
	int	j;
	int	k;
	char	*tmp;

	i = 0;
	while (result[i])
		i++;
	if (i <= 1)	
		return ;
	j = 0;
	while (j < i - 1)	
	{
		k = 0;
		while (result[k] && result[k + 1])
		{
			if (ft_strcmp(result[k], result[k + 1]) > 0)
			{
				tmp = result[k];
				result[k] = result[k + 1];
				result[k + 1] = tmp;
			}
			k++;	
		}
		j++;
	}
}

void	free_result(char **result)
{
	int	i;

	i = 0;
	while (result[i])
	{
		free(result[i]);
		i++;
	}
	free(result);
}

void	init_glob_struct(t_token *cur_token_struct,t_glob *glob, bool *status)
{
	glob->nbr_file = count_nbr_file(cur_token_struct);
	if (glob->nbr_file < 0)
	{
		*status = false;
		return ;
	}
	glob->dir = opendir(".");
	if (!glob->dir)
	{
		*status = false;
		return ;
	}	
	glob->result = malloc(sizeof(char *) * (glob->nbr_file + 1));
	if (!glob->result)
	{
		*status = false;
		return ;
	}
	glob->entry = readdir(glob->dir);
	*status = true;
}

char	**fill_array_result(t_token *cur_token_struct, t_glob *glob, bool *status)
{
	int		i;	

	i = 0;
	while (glob->entry != NULL)
	{
		if (glob->entry->d_name[0] == '.' && cur_token_struct->result[0] != '.')
		{	
			glob->entry = readdir(glob->dir);
			continue ;
		}
		if (ft_fnmatch(cur_token_struct->result, glob->entry->d_name))
		{
			glob->result[i] = ft_strdup(glob->entry->d_name);
			if (!glob->result[i])
				return (*status = false, free_result(glob->result), NULL);
			i++;
		}
		glob->entry = readdir(glob->dir);
	}
	glob->result[i] = NULL;
	return (glob->result);
}

char	**read_files_to_array(t_token *cur_token_struct, bool *status)
{
	t_glob	glob;
	int		i;

	init_glob_struct(cur_token_struct, &glob, status);
	if (*status == false)
		return (closedir(glob.dir), NULL);
	i = 0;
	glob.result = fill_array_result(cur_token_struct, &glob, status);
	if (*status == false)
		return (closedir(glob.dir), NULL);
	closedir(glob.dir);
	sort_result(glob.result);
	*status = true;
	return (glob.result);
}

t_list	*create_expanded_token_list(t_list *token_list, bool *status)
{
	t_token	*cur_token_struct;
	t_list	*new_token_list;
	char	**result;
	
	cur_token_struct = (t_token *)token_list->content;
	result = read_files_to_array(cur_token_struct, status);
	if (status == false)
		return (NULL);
	new_token_list = convert_argv_to_list(result, status);
	free_result(result);	
	if (status == false) 
		return (NULL);
	return (new_token_list);
}

void	insert_new_token_list(t_glob_lists *glob_list, t_list *token_list, bool *status)
{
	glob_list->new_token_list = create_expanded_token_list(token_list, status);
	if (*status == false)
		return ;
	if (ft_lstsize(glob_list->new_token_list) == 0)	
	{
		*status = true;
		token_list = glob_list->next;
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
	bool	status;

	glob_list.head_token_list = token_list;
	glob_list.prev = NULL;
	while (token_list)
	{
		glob_list.next = token_list->next;
		if (should_be_expand(token_list))
		{
			insert_new_token_list(&glob_list, token_list, &status);
			if (status == false)
				return (ft_lstclear(&glob_list.head_token_list, delete_token), NULL);
			if (ft_lstsize(glob_list.new_token_list) == 0 && status == true)
			{
				token_list = glob_list.next;
				continue ;
			}
			ft_lstdelone(token_list, delete_token);
		}
		else
			glob_list.prev = token_list;
		token_list = glob_list.next;
	}
	return (glob_list.head_token_list);
}
