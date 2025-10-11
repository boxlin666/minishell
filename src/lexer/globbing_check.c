/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globbing_check.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/11 17:25:03 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <dirent.h>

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
		if (seg_node->seg_type == LITERAL && ft_strchr(seg_node->content, '*'))
			to_expand = true;
		seg_list = seg_list->next;
	}
	return (to_expand);
}
