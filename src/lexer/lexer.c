/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 18:41:15 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/10 00:06:42 by yanzhao          ###   ########.fr       */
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
int	handle_normal_state(t_lexer *lexer, char *cmd_line, int i_cmd)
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
int	handle_double_quote(t_lexer *lexer, char c_cmd_line)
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
int	handle_single_quote(t_lexer *lexer, char c_cmd_line)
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
 * @brief Tokenizes a command line string into a linked list.
 * @param cmd_line The raw command line string to be tokenized.
 * @return A pointer to the head of the token list on success.
 * NULL on memory failure or if an unclosed quote is detected.
 * @note Frees all resources automatically on failure.
 */
t_list	*create_token_list(char *cmd_line)
{
	int		i;
	int		ret;
	t_lexer	lexer;

	if (!init_lexer(&lexer))
		return (NULL);
	i = 0;
	while (cmd_line[i])
	{
		if (lexer.state == NORMAL)
			ret = handle_normal_state(&lexer, cmd_line, i);
		else if (lexer.state == IN_DOUBLE_QUOTE)
			ret = handle_double_quote(&lexer, cmd_line[i]);
		else if (lexer.state == IN_SINGLE_QUOTE)
			ret = handle_single_quote(&lexer, cmd_line[i]);
		if (!ret)
			return (NULL);
		i += ret;
	}
	if (lexer.state != NORMAL)
		return (clean_up_lexer(&lexer, "Unclosed quote\n"), NULL);
	if (!add_token_node(&lexer, WORD))
		return (NULL);
	return (free(lexer.buffer), lexer.head);
}

t_list	*update_token_list(char *cmd_line)
{
	t_list	*token_list_head;
	t_list	*current_token_node;
	t_token	*current_token;

	token_list_head = create_token_list(cmd_line);
	if (!token_list_head)
		return (NULL);
	current_token_node = token_list_head;
	while (current_token_node)
	{
		current_token = (t_token *)current_token_node->content;
		if (current_token->type == WORD)
		{
			current_token->segments = create_segments(current_token->content);
			if (!current_token->segments)
				return (ft_lstclear(&token_list_head, delete_token), NULL);
		}
		current_token_node = current_token_node->next;
	}
	return (token_list_head);
}
