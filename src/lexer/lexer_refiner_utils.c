/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_refiner_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 23:43:45 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/10 19:49:19 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

void	delete_segment(void *content)
{
	t_segment	*segment;

	segment = (t_segment *)content;
	if (segment->content)
		free(segment->content);
	free(segment);
}

t_segment	*create_segment_node(char *buffer)
{
	t_segment	*new_segment;

	new_segment = malloc(sizeof(t_segment));
	if (!new_segment)
		return (NULL);
	new_segment->content = ft_strdup(buffer);
	if (!new_segment->content)
	{
		free(new_segment);
		return (NULL);
	}
	return (new_segment);
}

t_seg_type	get_segment_type(char *segment_content, t_state state)
{
	if (state == IN_SINGLE_QUOTE)
		return (S_QUOTED_LITERAL);
	if (ft_strchr(segment_content, '$'))
	{
		if (state == NORMAL)
			return (VAR_EXPANSION);
		else if (state == IN_DOUBLE_QUOTE)
			return (D_QUOTED_VAR);
	}
	else
	{
		if (state == NORMAL)
			return (LITERAL);
		else if (state == IN_DOUBLE_QUOTE)
			return (D_QUOTED_LITERAL);
	}
	return (UNDEFINED_SEG_TYPE);
}

int	add_seg_node(t_list **segments_head, t_refiner *refiner, t_state state)
{
	t_segment	*segment;
	t_list		*list;

	if (refiner->buffer_index == 0)
	{
		if (state == NORMAL)
			return (1);
		else
			segment = create_segment_node("");
	}
	else
	{
		refiner->buffer[refiner->buffer_index] = '\0';
		segment = create_segment_node(refiner->buffer);
	}
	if (!segment)
		return (0);
	refiner->buffer_index = 0;
	segment->seg_type = get_segment_type(segment->content, state);
	list = ft_lstnew(segment);
	if (!list)
		return (delete_segment(segment), 0);
	ft_lstadd_back(segments_head, list);
	return (1);
}

int	init_refiner(t_refiner *refiner, char *str)
{
	refiner->buffer = malloc(ft_strlen(str) + 1);
	if (!refiner->buffer)
		return (0);
	refiner->buffer_index = 0;
	return (1);
}
