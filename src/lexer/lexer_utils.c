/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 18:26:59 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/11 21:06:53 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

/**
 * @brief Initializes the lexer struct.
 * @param lexer struct to be initialized.
 * @return 1 on success, 0 on memory failure.
 */
int	init_lexer(t_lexer *lexer)
{
	lexer->head = NULL;
	lexer->buffer_index = 0;
	lexer->buffer_size = INIT_LEX_BUFSIZE;
	lexer->buffer = malloc(lexer->buffer_size);
	lexer->buffer[0] = '\0';
	if (!lexer->buffer)
		return (0);
	lexer->state = NORMAL;
	lexer->prev_quoted = 0;
	return (1);
}

/**
 * @brief Appends a character to the lexer's buffer, resizing it if full.
 * @param lexer The lexer state, containing the buffer to modify.
 * @param c_cmd_line The character to append.
 * @return 1 on success, 0 on memory failure.
 */
int	lexer_append_char(t_lexer *lexer, char c_cmd_line)
{
	char	*new_buffer;

	if (lexer->buffer_index >= lexer->buffer_size - 1)
	{
		lexer->buffer_size *= 2;
		new_buffer = malloc(lexer->buffer_size);
		if (!new_buffer)
			return (clean_up_lexer(lexer, "malloc fail"), 0);
		ft_memcpy(new_buffer, lexer->buffer, lexer->buffer_index);
		free(lexer->buffer);
		lexer->buffer = new_buffer;
	}
	lexer->buffer[lexer->buffer_index] = c_cmd_line;
	lexer->buffer_index++;
	lexer->buffer[lexer->buffer_index] = '\0';
	return (1);
}

/**
 * @brief Identifies a single-char operator
 * @return 1 if true, 0 if false.
 */
int	is_single_c_token(char c_cmd_line)
{
	if (c_cmd_line == '>' || c_cmd_line == '<' || c_cmd_line == '|'
		|| c_cmd_line == '(' || c_cmd_line == ')')
		return (1);
	return (0);
}

/**
 * @brief Identifies a two-char operator
 * @return 1 if true, 0 if false.
 */
int	is_double_c_token(char c_cmd_line1, char c_cmd_line2)
{
	if ((c_cmd_line1 == '>' && c_cmd_line2 == '>')
		|| (c_cmd_line1 == '<' && c_cmd_line2 == '<')
		|| (c_cmd_line1 == '>' && c_cmd_line2 == '|')
		|| (c_cmd_line1 == '|' && c_cmd_line2 == '|')
		|| (c_cmd_line1 == '&' && c_cmd_line2 == '&'))
		return (1);
	return (0);
}
