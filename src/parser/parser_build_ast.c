/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_build_ast.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/06 19:08:01 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "minishell.h"
#include "xwarp.h"

/**
 * @brief Check if the start token is valid before pipeline 
 * or the start token is valid after pipeline 
 */
bool	is_command_boundary_ok(t_list *tokens)
{
	t_token_type	token_type;

	token_type = peek_token_type(tokens);
	if (token_type == PIPE || token_type == AND_OP
		|| token_type == OR_OP || token_type == RPAREN
		|| token_type == TOKEN_EOF)
		return (false);
	return (true);
}

/**
 * @brief Parses the highest precedence units: 
 * a grouped command or a simple command.
 * Parentheses are now treated purely for precedence grouping.
 * @param tokens A pointer to the current position in the token list.
 * @return An AST node representing the parsed unit.
 * @note sub_ast represents the AST parsed inside the parentheses.
 * 1st check if the start token is valid to generate a simple command
 * 2nd generate the sub ast node
 * 3rd if the unit is not ended up by ")", then syntax error
 * if not covered by "()", then it is just a simple cmd
 */
t_ast_node	*parse_unit(t_list **tokens)
{
	t_ast_node	*sub_ast;

	if (peek_token_type(*tokens) == LPAREN)
	{
		consume_token(tokens);
		if (is_command_boundary_ok(*tokens))
			return (parser_error(*tokens));
		sub_ast = parse_and_or(tokens);
		if (!sub_ast)
			return (NULL);
		if (peek_token_type(*tokens) != RPAREN)
		{
			free_ast(sub_ast);
			return (parser_error(*tokens));
		}
		consume_token(tokens);
		return (sub_ast);
	}
	else
		return (parse_simple_command(tokens));
}

/**
 * @brief Parses a pipeline (a series of commands connected by '|').
 * Pipe has a higher precedence than AND/OR.
 * @param tokens A pointer to the current position in the token list.
 * @return An AST node representing the entire pipeline.
 * @note 1st check if the start token is valid before pipeline.
 * 2nd after finishing parsing for the left node, 
 * we parse the right side of the pipeline in the loop.
 * 3rd assemble the left node and right node, left node becomes root.
 */
t_ast_node	*parse_pipeline(t_list **tokens)
{
	t_ast_node	*left_node;
	t_ast_node	*right_node;

	if (!is_command_boundary_ok(*tokens))
		return (parser_error(*tokens));
	left_node = parse_unit(tokens);
	if (!left_node)
		return (NULL);
	while (peek_token_type(*tokens) == PIPE)
	{
		consume_token(tokens);
		if (!is_command_boundary_ok(*tokens))
			return (free_ast(left_node), parser_error(*tokens));
		right_node = parse_unit(tokens);
		if (!right_node)
		{
			free_ast(left_node);
			return (NULL);
		}
		left_node = create_binary_op_node(NODE_PIPE, left_node, right_node);
	}
	return (left_node);
}

/**
 * @brief Parses AND (&&) and OR (||) operators.
 * This is the entry point for parsing, as these have the lowest precedence.
 * @param tokens A pointer to the current position in the token list.
 * @return The root of the fully constructed AST.
 * @note: 1st parse the leftmost pipeline
 * 2nd after encountering "||" "&&" parse the right side
 * 3rd assemble the left node and right node, left node becomes root.
 */
t_ast_node	*parse_and_or(t_list **tokens)
{
	t_ast_node	*left_node;
	t_ast_node	*right_node;
	t_node_type	cur_ast_type;

	left_node = parse_pipeline(tokens);
	if (!left_node)
		return (NULL);
	while (peek_token_type(*tokens) == AND_OP
		|| peek_token_type(*tokens) == OR_OP)
	{
		if (peek_token_type(*tokens) == AND_OP)
			cur_ast_type = NODE_AND;
		else
			cur_ast_type = NODE_OR;
		consume_token(tokens);
		right_node = parse_pipeline(tokens);
		if (!right_node)
			return (free_ast(left_node), NULL);
		left_node = create_binary_op_node(cur_ast_type, left_node, right_node);
	}
	return (left_node);
}

/**
 * @brief The main entry point to build the AST from a token list.
 * @param tokens The head of the linked list of tokens.
 * @return The root node of the generated AST. Returns NULL on failure.
 * @note a command line should NOT start with TOKEN_EOF
 * after parsing, we should only have one token node (TOKEN EOF),
 * if not, there is a syntax error (ex: "echo hello)" "(echo hello) ls" )
 */
t_ast_node	*build_ast(t_list *tokens)
{
	t_list		*current;
	t_ast_node	*root;

	current = tokens;
	if (!current || peek_token_type(current) == TOKEN_EOF)
		return (NULL);
	root = parse_and_or(&current);
	if (!root)
		return (NULL);
	if (peek_token_type(current) != TOKEN_EOF)
	{
		free_ast(root);
		return (parser_error(current));
	}
	return (root);
}
