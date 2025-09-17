/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_refiner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 23:43:45 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/10 23:44:34 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

/**
 * @brief Handles a character when the refiner is in the NORMAL state.
 * If a quote is found, finalizes the current literal segment and
 * switches the state. Otherwise, appends the character to the buffer.
 * @return 1 on success, 0 on failure.
 */
int	handle_seg_normal_mode(t_list **seg_head, t_refiner *refiner,
	t_state *state, char c)
{
	if (c == '\"' || c == '\'')
	{
		if (!add_seg_node(seg_head, refiner, *state))
			return (0);
		if (c == '\"')
			*state = IN_DOUBLE_QUOTE;
		else if (c == '\'')
			*state = IN_SINGLE_QUOTE;
	}
	else
	{
		refiner->buffer[refiner->buffer_index] = c;
		(refiner->buffer_index)++;
	}
	return (1);
}

/**
 * @brief Handles a character when the refiner is in a quoted state.
 * If a matching closing quote is found, finalizes the quoted segment
 * and returns to the NORMAL state. Otherwise, appends the character.
 * @return 1 on success, 0 on failure.
 */
int	handle_seg_quoted_mode(t_list **seg_head, t_refiner *refiner,
	t_state *state, char c)
{
	if ((c == '\"' && *state == IN_DOUBLE_QUOTE)
		|| (c == '\'' && *state == IN_SINGLE_QUOTE))
	{
		if (!add_seg_node(seg_head, refiner, *state))
			return (0);
		*state = NORMAL;
	}
	else
	{
		refiner->buffer[refiner->buffer_index] = c;
		(refiner->buffer_index)++;
	}
	return (1);
}

/**
 * @brief Segments a token's string content into a list of semantic parts.
 * @param str The content string from a WORD token.
 * @return A pointer to the head of the segment list on success.
 * @return NULL on memory failure or if quotes are unclosed within the string.
 * @note Frees all allocated resources on failure.
 */
t_list	*create_segments(char *str)
{
	t_list		*seg_head;
	t_refiner	refiner;
	t_state		state;
	int			ret;

	seg_head = NULL;
	if (!init_refiner(&refiner, str))
		return (NULL);
	state = NORMAL;
	while (*str)
	{
		if (state == NORMAL)
			ret = handle_seg_normal_mode(&seg_head, &refiner, &state, *str);
		else if (state == IN_DOUBLE_QUOTE || state == IN_SINGLE_QUOTE)
			ret = handle_seg_quoted_mode(&seg_head, &refiner, &state, *str);
		if (!ret)
			return (ft_lstclear(&seg_head, delete_segment),
				free(refiner.buffer), NULL);
		str++;
	}
	if (!add_seg_node(&seg_head, &refiner, state))
		return (ft_lstclear(&seg_head, delete_segment),
			free(refiner.buffer), NULL);
	return (free(refiner.buffer), seg_head);
}
