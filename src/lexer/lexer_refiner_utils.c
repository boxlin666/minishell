/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_refiner_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 23:43:45 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/16 16:48:09 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

/**
 * @brief Frees a t_segment and its content. Used as a callback for ft_lstclear.
 * @param content A void pointer to the t_segment to be freed.
 */
void	delete_segment(void *content)
{
	t_segment	*segment;

	segment = (t_segment *)content;
	if (segment->content)
		free(segment->content);
	if (segment->str_expand)
		free(segment->str_expand);
	free(segment);
}

/**
 * @brief Creates a new t_segment node with a copy of the buffer.
 * @param buffer The string content for the new segment.
 * @return Pointer to the new t_segment, or NULL on failure.
 */
t_segment	*create_segment_node(char *buffer)
{
	t_segment	*new_segment;

	new_segment = ft_calloc(1, sizeof(t_segment));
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

/**
 * @brief Determines the type of a segment based on its content and final state.
 * @param segment_content The content string of the segment.
 * @param state The state when the segment was finalized.
 * @return The appropriate t_seg_type for the segment.
 */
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

/**
 * @brief Creates a segment from the refiner's buffer and adds it to the list.
 * Handles empty segments correctly, creating them only if they originate
 * from a quoted context. Resets the buffer after creation.
 * @return 1 on success, 0 on failure.
 */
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

/**
 * @brief Initializes the refiner struct, allocating its buffer.
 * @param refiner Pointer to the t_refiner struct to initialize.
 * @param str The input string, used to determine initial buffer size.
 * @return 1 on success, 0 on memory failure.
 */
int	init_refiner(t_refiner *refiner, char *str)
{
	refiner->buffer = malloc(ft_strlen(str) + 1);
	if (!refiner->buffer)
		return (0);
	refiner->buffer_index = 0;
	return (1);
}
