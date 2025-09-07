/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_test.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 23:27:53 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/07 23:29:19 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

void	print_list(t_list *list)
{
	t_token	*token;

	while (list)
	{
		token = (t_token *)list->content;
		printf("token->content = %s       ", token->content);
		if (token->type == WORD)
			printf("token->type = WORD\n");
		else if (token->type == PIPE)
			printf("token->type = PIPE\n");
		else if (token->type == REDIR_APPEND)
			printf("token->type = REDIR_APPEND\n");
		else if (token->type == REDIR_IN)
			printf("token->type = REDIR_IN\n");
		else if (token->type == REDIR_OUT)
			printf("token->type = REDIR_OUT\n");
		else if (token->type == HEREDOC)
			printf("token->type = HEREDOC\n");
		else if (token->type == AND_OP)
			printf("token->type = AND_OP\n");
		else if (token->type == OR_OP)
			printf("token->type = OR_OP\n");
		else if (token->type == LPAREN)
			printf("token->type = LPAREN\n");
		else if (token->type == RPAREN)
			printf("token->type = RPAREN\n");
		else if (token->type == WILDCARD)
			printf("token->type = WILDCARD\n");
		list = list->next;
	}
}

void	lexer_test(int argc, char **argv)
{
	t_list	*head;

	if (argc == 2)
	{
		head = create_token_list(argv[1]);
		if (!head)
			return ;
		print_list(head);
		ft_lstclear(&head, delete_token);
	}
}
