/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_token.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 18:28:57 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/16 22:27:26 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

/**
 * @brief Allocates and initializes a new token with a copy of the buffer.
 * @param buffer The string content to be copied into the new token.
 * @return A pointer to the new t_token, or NULL if memory allocation fails.
 */
t_token	*create_token_node(char *buffer)
{
	t_token	*new_token;

	new_token = ft_calloc(1, sizeof(t_token));
	if (!new_token)
		return (NULL);
	new_token->content = ft_strdup(buffer);
	if (!new_token->content)
	{
		free(new_token);
		return (NULL);
	}
	new_token->globbing_new_token = false;
	new_token->segments = NULL;
	new_token->result = NULL;
	return (new_token);
}

/**
 * @brief Finalizes buffer content into a token and adds it to the token list.
 *
 * This function is called when a token boundary is reached. It correctly
 * handles creating empty tokens for quoted strings (e.g., "") while
 * ignoring empty tokens from whitespace.
 *
 * @param lexer The lexer's state, containing the buffer and token list.
 * @param token_type The t_token_type to assign to the new token (e.g., WORD).
 * @return 1 on success, 0 on memory failure.
 */
int	add_token_node(t_lexer *lexer, t_token_type token_type)
{
	t_token	*token;
	t_list	*list;

	if (lexer->buffer_index == 0)
	{
		if (!lexer->prev_quoted)
			return (1);
		else
			token = create_token_node("");
	}
	else
		token = create_token_node(lexer->buffer);
	if (!token)
		return (clean_up_lexer(lexer, "malloc fail\n"), 0);
	lexer->buffer_index = 0;
	token->type = token_type;
	list = ft_lstnew(token);
	if (!list)
	{
		delete_token(token);
		clean_up_lexer(lexer, "malloc fail\n");
		return (0);
	}
	ft_lstadd_back(&lexer->head, list);
	return (1);
}

/**
 * @brief create a token for a one-char operator(e.g. >, |).
 * @param lexer the lexer's state
 * @param c_cmd_line the char of the operator.
 * @return 1 on success (the number of chars from new token).
 * 0 on memory failure.
 * @note Frees all resources automatically on failure 
 * by lexer_append_char and add_token_node functions.
 */
int	add_single_c_token(t_lexer *lexer, char c_cmd_line)
{
	t_token_type	token_type;

	token_type = UNDEFINED_TOKEN;
	lexer->prev_quoted = 0;
	if (!lexer_append_char(lexer, c_cmd_line))
		return (0);
	if (c_cmd_line == '>')
		token_type = REDIR_OUT;
	else if (c_cmd_line == '<')
		token_type = REDIR_IN;
	else if (c_cmd_line == '|')
		token_type = PIPE;
	else if (c_cmd_line == '(')
		token_type = LPAREN;
	else if (c_cmd_line == ')')
		token_type = RPAREN;
	if (!add_token_node(lexer, token_type))
		return (0);
	return (1);
}

/**
 * @brief create a token for a two-chars operator(e.g. >>, &&).
 * @param lexer the lexer's state
 * @param c_cmd_line1 the 1st char of the operator.
 * @param c_cmd_line2 the 2nd char of the operator.
 * @return 2 on success (the number of chars from new token).
 * 0 on memory failure.
 * @note Frees all resources automatically on failure 
 * by lexer_append_char and add_token_node functions.
 */
int	add_double_c_token(t_lexer *lexer, char c_cmd_line1, char c_cmd_line2)
{
	t_token_type	token_type;

	token_type = UNDEFINED_TOKEN;
	lexer->prev_quoted = 0;
	if (!lexer_append_char(lexer, c_cmd_line1))
		return (0);
	if (!lexer_append_char(lexer, c_cmd_line2))
		return (0);
	if (c_cmd_line1 == '>' && c_cmd_line2 == '>')
		token_type = REDIR_APPEND;
	else if (c_cmd_line1 == '<' && c_cmd_line2 == '<')
		token_type = HEREDOC;
	else if (c_cmd_line1 == '>' && c_cmd_line2 == '|')
		token_type = REDIR_OUT;
	else if (c_cmd_line1 == '|' && c_cmd_line2 == '|')
		token_type = OR_OP;
	else if (c_cmd_line1 == '&' && c_cmd_line2 == '&')
		token_type = AND_OP;
	if (!add_token_node(lexer, token_type))
		return (0);
	return (2);
}
