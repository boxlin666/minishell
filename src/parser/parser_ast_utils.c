/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_ast_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/31 14:49:02 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

t_token_type	peek_token_type(t_list *tokens)
{
	if (!tokens)
		return (TOKEN_EOF);
	return (((t_token *)tokens->content)->type);
}

void	*parser_error(t_list *tokens)
{
	t_token	*token_struct;

	ft_fprintf(2, "minishell: syntax error near unexpected token `");
	if (!tokens || peek_token_type(tokens) == TOKEN_EOF)
		ft_fprintf(2, "newline");
	else
	{
		token_struct = (t_token *)(tokens->content);
		ft_fprintf(2, "%s", token_struct->result);
	}
	ft_fprintf(2, "'\n");
	return (NULL);
}

void	consume_token(t_list **tokens)
{
	if (tokens && *tokens)
	{
		*tokens = (*tokens)->next;
	}
}

t_ast_node	*create_binary_op_node(t_node_type type, t_ast_node *left,
		t_ast_node *right)
{
	t_ast_node	*node;

	node = ft_calloc(1, sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = type;
	node->u_data.s_binary_op.left = left;
	node->u_data.s_binary_op.right = right;
	return (node);
}

bool	is_redirection(t_token_type type)
{
	return (type == REDIR_IN || type == REDIR_OUT || type == REDIR_APPEND
		|| type == HEREDOC);
}
