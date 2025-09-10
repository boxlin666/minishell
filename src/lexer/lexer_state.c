/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 18:41:15 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/11 00:00:52 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

/**
 * @brief Processes a character in the NORMAL lexer state.
 * It finalizes the current WORD token when a boundary 
 * (space or metachar) is found, creates new tokens for any
 * metachars, and transitions to a quote state if a quote is found.
 * Otherwise, it appends the character to the current token buffer.
 * @param lexer A pointer to the lexer's state structure.
 * @param cmd_line The command line string being processed.
 * @param i_cmd The current index within the command line.
 * @return The number of characters consumed (1 or 2) on success.
 * Returns 0 on a memory allocation failure.
 */
static int	handle_normal_state(t_lexer *lexer, char *cmd_line, int i_cmd)
{
	if (cmd_line[i_cmd] == ' '
		|| cmd_line[i_cmd] == '\t'
		|| cmd_line[i_cmd] == '\n'
		|| is_double_c_token(cmd_line[i_cmd], cmd_line[i_cmd + 1])
		|| is_single_c_token(cmd_line[i_cmd]))
	{
		if (!add_token_node(lexer, WORD))
			return (0);
		lexer->prev_quoted = 0;
		if (cmd_line[i_cmd] == ' '
			|| cmd_line[i_cmd] == '\t' || cmd_line[i_cmd] == '\n')
			return (1);
		else if (is_double_c_token(cmd_line[i_cmd], cmd_line[i_cmd + 1]))
			return (add_double_c_token
				(lexer, cmd_line[i_cmd], cmd_line[i_cmd + 1]));
		else if (is_single_c_token(cmd_line[i_cmd]))
			return (add_single_c_token(lexer, cmd_line[i_cmd]));
	}
	else if (cmd_line[i_cmd] == '\"')
		lexer->state = IN_DOUBLE_QUOTE;
	else if (cmd_line[i_cmd] == '\'')
		lexer->state = IN_SINGLE_QUOTE;
	return (lexer_append_char(lexer, cmd_line[i_cmd]));
}

/**
 * @brief Appends a character to the buffer while in the double-quote state. 
 * updates the state to "NORMAL" if ending double quote is detected.
 * @param lexer a pointer to the lexer state structure.
 * @param c_cmd_line the char from the command line to process. 
 * @return 1 on success, 0 on memory allocation failure. 
 */
static int	handle_double_quote(t_lexer *lexer, char c_cmd_line)
{
	if (c_cmd_line == '\"')
	{
		lexer_append_char(lexer, c_cmd_line);
		lexer->state = NORMAL;
		lexer->prev_quoted = 1;
	}
	else
		return (lexer_append_char(lexer, c_cmd_line));
	return (1);
}

/**
 * @brief Appends a character to the buffer while in the single-quote state. 
 * updates the state to "NORMAL" if ending single quote is detected.
 * @param lexer a pointer to the lexer state structure.
 * @param c_cmd_line the char from the command line to process. 
 * @return 1 on success, 0 on memory allocation failure.
 */
static int	handle_single_quote(t_lexer *lexer, char c_cmd_line)
{
	if (c_cmd_line == '\'')
	{
		lexer_append_char(lexer, c_cmd_line);
		lexer->state = NORMAL;
		lexer->prev_quoted = 1;
	}
	else
		return (lexer_append_char(lexer, c_cmd_line));
	return (1);
}

/**
 * @brief scan each char from cmd_line strings to build token linked list.
 * @param lexer a pointer to the lexer state structure.
 * @param cmd_line The raw command line string to be tokenized.
 * @return 1 on success, 0 on memory allocation failure.
 */
int	lexer_main_loop(char *cmd_line, t_lexer *lexer)
{
	int	i;
	int	ret;

	i = 0;
	while (cmd_line[i])
	{
		if (lexer->state == NORMAL)
			ret = handle_normal_state(lexer, cmd_line, i);
		else if (lexer->state == IN_DOUBLE_QUOTE)
			ret = handle_double_quote(lexer, cmd_line[i]);
		else if (lexer->state == IN_SINGLE_QUOTE)
			ret = handle_single_quote(lexer, cmd_line[i]);
		if (!ret)
			return (0);
		i += ret;
	}
	return (1);
}
