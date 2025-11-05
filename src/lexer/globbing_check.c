/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globbing_check.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/11/05 20:36:47 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <dirent.h>
#include "libft.h"

int	count_wd(char *str)
{
	int	result;

	result = 0;
	while (*str)
	{
		if (*str == '*')
			result++;
		str++;
	}
	return (result);
}

char	*add_backlash(char *str)
{
	int		i;
	int		j;
	int		nbr_wd;
	char	*result;

	nbr_wd = count_wd(str);
	result = malloc(ft_strlen(str) + nbr_wd + 1);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == '*')
		{
			result[j++] = '\\';
			result[j++] = str[i++];
		}
		else
			result[j++] = str[i++];
	}
	result[j] = '\0';
	return (result);
}

char	*generate_wildcard_string(t_list *seg_list)
{
	t_segment	*seg_node;
	char		*str;
	char		*new_str;
	char		*tmp;

	str = NULL;
	tmp = NULL;
	while (seg_list)
	{
		seg_node = (t_segment *)seg_list->content;
		if (seg_node->seg_type == S_QUOTED_LITERAL
			|| seg_node->seg_type == D_QUOTED_LITERAL
			|| seg_node->seg_type == D_QUOTED_VAR)
		{
			new_str = add_backlash(seg_node->str_expand);
			tmp = ft_strjoin_expand(str, new_str);
			free(new_str);
		}
		else
			tmp = ft_strjoin_expand(str, seg_node->str_expand);
		free(str);
		str = tmp;
		seg_list = seg_list->next;
	}
	return (str);
}

bool	should_be_expand_helper(char *str)
{
	int		i;
	bool	to_expand;

	i = 0;
	to_expand = false;
	if (!str)
		return (to_expand);
	while (str[i])
	{
		if (str[i] == '\\' && str[i + 1] == '*')
				i += 2;
		else if (str[i] == '*')
			return (true);
		else
			i++;
	}
	return (to_expand);
}

bool	should_be_expand(t_list *token_list)
{
	t_token	*cur_token_struct;
	t_list	*seg_list;
	bool	to_expand;

	cur_token_struct = (t_token *)token_list->content;
	to_expand = false;
	if (cur_token_struct->type != WORD)
		return (to_expand);
	seg_list = cur_token_struct->segments;
	cur_token_struct->wildcard = generate_wildcard_string(seg_list);
	to_expand = should_be_expand_helper(cur_token_struct->wildcard);
	return (to_expand);
}
