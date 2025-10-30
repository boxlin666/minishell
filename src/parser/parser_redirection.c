/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_redirection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 13:44:32 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "minishell.h"
#include "parser.h"

t_redir_type	convert_token_type_to_redir_type(t_token_type type)
{
	if (type == REDIR_IN)
		return (REDIR_INPUT);
	else if (type == REDIR_OUT)
		return (REDIR_OUTPUT);
	else if (type == REDIR_APPEND)
		return (_REDIR_APPEND);
	else if (type == HEREDOC)
		return (REDIR_HEREDOC);
	return (REDIR_NONE);
}

int	is_ambiguous_redirect(t_list *token)
{
	t_token		*token_struct;
	t_token		*next_token_struct;
	t_list		*seg_list;
	t_segment	*seg_struct;

	if (!token)
		return (0);
	token_struct = (t_token *)token->content;
	if (token_struct->type != WORD)
		return (0);
	next_token_struct = (t_token *)(token->next)->content;
	if (token_struct->globbing_new_token == false)
		return (0);
	if (token_struct->globbing_new_token == true
		&& next_token_struct->globbing_new_token == true)
		return (1);
	if (!token_struct->segments)
		return (0);
	seg_list = (t_list *)token_struct->segments;
	seg_struct = (t_segment *)seg_list->content;
	if (ft_lstsize(seg_list) == 1 && seg_struct->seg_type == VAR_EXPANSION
		&& ft_strlen(token_struct->result) == 0)
		return (1);
	return (0);
}

void	print_ambiguous_redirect(t_list *token)
{
	t_token		*token_struct;
	t_list		*seg_list;
	t_segment	*seg_struct;

	token_struct = (t_token *)token->content;
	seg_list = (t_list *)token_struct->segments;
	if (!seg_list)
	{
		ft_fprintf(2, "minishell: %s ambiguous redirect\n",
			token_struct->before_wildcard);
		return ;
	}
	seg_struct = (t_segment *)seg_list->content;
	ft_fprintf(2, "minishell: %s ambiguous redirect\n", seg_struct->content);
}

/*
 * @brief Creates and populates a new t_redir struct.
 *
 * This function allocates a new redirection structure and fills its
 * type and filename based on the provided tokens. It also handles
 * heredoc 'to_expand' flag logic.
 *
 * @param tokens        A pointer to the token list (to get the filename).
 * @param redir_type    The token type of the redirection (e.g., HEREDOC).
 * @return A t_redir pointer on success, or NULL on failure.
 */
t_redir	*create_redir_struct(t_list **tokens, t_token_type redir_type)
{
	t_redir	*redir;

	redir = ft_calloc(1, sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = convert_token_type_to_redir_type(redir_type);
	redir->filename = ft_strdup(((t_token *)(*tokens)->content)->result);
	if (!redir->filename)
		return (free(redir), NULL);
	redir->heredoc_fd = -1;
	if (redir_type == HEREDOC)
		redir->to_expand = heredoc_body_to_expand(*tokens);
	else
		redir->to_expand = false;
	return (redir);
}

/**
 * @brief Parses a redirection and adds it to a t_ast_node's redirs list.
 *
 * This function consumes the redirection token (e.g., '>'), validates
 * the target filename, creates the t_redir struct, and appends it
 * to the t_ast_node's redirection list.
 *
 * @param tokens The pointer to the token list.
 * @param node   The target t_ast_node to which the redirection will be added.
 * @return 0 on success, or -1 on failure.
 */
int	add_redir_to_node(t_list **tokens, t_ast_node *node)
{
	t_redir			*redir;
	t_token_type	redir_type;
	t_list			*new_redir_node;

	redir_type = peek_token_type(*tokens);
	consume_token(tokens);
	if (!*tokens || peek_token_type(*tokens) != WORD
		|| is_ambiguous_redirect(*tokens))
	{
		if (is_ambiguous_redirect(*tokens))
			return (print_ambiguous_redirect(*tokens), -1);
		return (parser_error(*tokens), -1);
	}
	redir = create_redir_struct(tokens, redir_type);
	if (!redir)
		return (-1);
	new_redir_node = ft_lstnew(redir);
	if (!new_redir_node)
		return (free(redir), -1);
	ft_lstadd_back(&node->redirs, new_redir_node);
	consume_token(tokens);
	return (0);
}
