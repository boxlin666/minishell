/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globbing_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/29 23:01:05 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <dirent.h>

t_token	*create_new_globbing_token(t_list *token_list, char *argv)
{
	t_token	*cur_token_struct;
	t_token	*token_node;

	token_node = ft_calloc(1, sizeof(t_token));
	if (!token_node)
		return (NULL);
	token_node->result = ft_strdup(argv);
	if (!token_node->result)
		return (free(token_node), NULL);
	token_node->type = WORD;
	token_node->globbing_new_token = true;
	cur_token_struct = (t_token *)token_list->content;
	token_node->before_wildcard = ft_strdup(cur_token_struct->result);
	if (!token_node->before_wildcard)
		return (free(token_node->result), free(token_node), NULL);
	return (token_node);
}

t_list	*convert_argv_to_list(t_list *token_list, char **argv, bool *status)
{
	t_token	*token_node;
	t_list	*head;
	t_list	*new_node;
	int		i;

	head = NULL;
	i = 0;
	*status = true;
	if (!argv)
		return (NULL);
	while (argv && argv[i])
	{
		token_node = create_new_globbing_token(token_list, argv[i]);
		if (!token_node)
			return (*status = false, ft_lstclear(&head, delete_token), NULL);
		new_node = ft_lstnew(token_node);
		if (!new_node)
			return (*status = false, free(token_node->result),
				free(token_node), ft_lstclear(&head, delete_token), NULL);
		ft_lstadd_back(&head, new_node);
		i++;
	}
	return (head);
}

void	sort_result(char **result)
{
	int		i;
	int		j;
	int		k;
	char	*tmp;

	i = 0;
	while (result[i])
		i++;
	if (i <= 1)
		return ;
	j = -1;
	while (j++, j < i - 1)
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

void	free_partial_result(char **result, int filled)
{
	int	j;

	if (!result)
		return ;
	j = 0;
	while (j < filled)
	{
		free(result[j]);
		j++;
	}
	free(result);
}
