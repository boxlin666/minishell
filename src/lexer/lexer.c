/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 18:41:15 by yanzhao           #+#    #+#             */
/*   Updated: 2025/11/05 20:32:07 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

/**
 * @brief Insert the last two tokens into the token linked list.
 * flush the lexer->buffer data to the 1st token node.
 * add an empty string as the content of 2nd token node in type TOKEN_EOF.
 * @param lexer A pointer to the lexer state structure.
 * @return 1 on success
 * 0 on memory failure or if an unclosed quote is detected.
 * @note Frees all resources automatically on failure.
 */
int	finalize_token_list(t_lexer *lexer)
{
	t_token	*eof_token;
	t_list	*list;

	if (lexer->state != NORMAL)
		return (clean_up_lexer
			(lexer, "Syntax error: Unterminated quoted string\n"), 0);
	if (!add_token_node(lexer, WORD))
		return (0);
	eof_token = create_token_node("");
	if (!eof_token)
		return (clean_up_lexer(lexer, "malloc fail\n"), 0);
	eof_token->type = TOKEN_EOF;
	list = ft_lstnew(eof_token);
	if (!list)
	{
		delete_token(eof_token);
		clean_up_lexer(lexer, "malloc fail\n");
		return (0);
	}
	ft_lstadd_back(&lexer->head, list);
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
	t_lexer	lexer;

	if (!init_lexer(&lexer))
		return (NULL);
	if (!lexer_main_loop(cmd_line, &lexer))
		return (NULL);
	if (!finalize_token_list(&lexer))
		return (NULL);
	return (free(lexer.buffer), lexer.head);
}

/**
 * @brief Add segments linked list for each token node in token linked list.
 * @param cmd_line The raw command line string to be tokenized.
 * @return A pointer to the head of the token list on success.
 * NULL on memory failure or if an unclosed quote is detected.
 * @note Frees all resources automatically on failure.
 */
t_list	*refine_token_list(char *cmd_line)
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
	free(cmd_line);
	cmd_line = NULL;
	return (token_list_head);
}

int	check_illegal_meta_char(t_segment *seg_node)
{
	if (ft_strchr(seg_node->content, '&')
		&& (seg_node->seg_type == D_QUOTED_VAR
			|| seg_node->seg_type == LITERAL
			|| seg_node->seg_type == VAR_EXPANSION))
		return (ft_putstr_fd("syntax error near unexpected token `&'\n", 2), 1);
	if (ft_strchr(seg_node->content, ';')
		&& (seg_node->seg_type == D_QUOTED_VAR
			|| seg_node->seg_type == LITERAL
			|| seg_node->seg_type == VAR_EXPANSION))
		return (ft_putstr_fd("syntax error near unexpected token `;'\n", 2), 1);
	return (0);
}

/** check for illegal meta-character inside token like "&" ";" */
int	check_for_illegal_token(t_list *token_list)
{
	t_token		*current_token;
	t_list		*current_segment;
	t_segment	*seg_node;

	while (token_list)
	{
		current_token = (t_token *)token_list->content;
		current_segment = current_token->segments;
		while (current_segment)
		{
			seg_node = (t_segment *)current_segment->content;
			if (check_illegal_meta_char(seg_node))
				return (1);
			current_segment = current_segment->next;
		}
		token_list = token_list->next;
	}
	return (0);
}
