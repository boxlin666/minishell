/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_unit.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 13:42:07 by helin             #+#    #+#             */
/*   Updated: 2025/11/02 19:59:08 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

/**
 * @brief Check if the start token is valid before pipeline
 * or the start token is valid after pipeline
 */
bool	is_command_boundary_ok(t_list *tokens)
{
	t_token_type	token_type;

	token_type = peek_token_type(tokens);
	if (token_type == PIPE || token_type == AND_OP || token_type == OR_OP
		|| token_type == RPAREN || token_type == TOKEN_EOF)
		return (false);
	return (true);
}

/**
 * @brief Handles parsing of a command unit grouped by parentheses.
 *
 * Consumes the opening parenthesis, parses the inner expression,
 * validates and consumes the closing parenthesis, creates a group node,
 * and attaches any subsequent redirections.
 *
 * @param tokens A pointer to the current position in the token list.
 * @return The AST node for the grouped command, or NULL on error.
 */
static t_ast_node	*parse_grouped_command(t_list **tokens)
{
	t_ast_node	*sub_ast;
	t_ast_node	*group_node;

	consume_token(tokens);
	if (!is_command_boundary_ok(*tokens))
		return (parser_error(*tokens));
	sub_ast = parse_and_or(tokens);
	if (!sub_ast)
		return (NULL);
	if (peek_token_type(*tokens) != RPAREN)
		return (free_ast(sub_ast), parser_error(*tokens));
	consume_token(tokens);
	group_node = create_group_node(sub_ast);
	if (!group_node)
		return (free_ast(sub_ast), NULL);
	while (is_redirection(peek_token_type(*tokens)))
	{
		if (add_redir_to_node(tokens, group_node) == -1)
		{
			free_ast(group_node);
			return (parser_error(*tokens));
		}
	}
	return (group_node);
}

/**
 * @brief Parses the highest priority unit
 *
 * This function acts as a dispatcher. If it sees an opening parenthesis,
 * it defers to parse_grouped_command. Otherwise, it assumes a
 * simple command and defers to parse_simple_command.
 *
 * @param tokens A pointer to the current position in the token list.
 * @return The AST node representing the parsed unit.
 */
t_ast_node	*parse_unit(t_list **tokens)
{
	if (peek_token_type(*tokens) == LPAREN)
		return (parse_grouped_command(tokens));
	else
		return (parse_simple_command(tokens));
}
