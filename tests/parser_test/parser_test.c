/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_test.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 23:27:53 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/03 17:15:08 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "parser.h"
#include "minishell.h"

/*void	print_segment_list(t_list *seg_list)
{
	t_segment	*segment;

	if (!seg_list)
	{
		printf("the segment list is NULL!\n");
		return ;
	}
	while (seg_list)
	{
		segment = (t_segment *)seg_list->content;
		printf("seg_list->content = %s  ", segment->content);
		if (segment->seg_type == LITERAL)
			printf("seg_type = LITERAL ");
		else if (segment->seg_type == VAR_EXPANSION)
			printf("seg_type = VAR_EXPANSION ");
		else if (segment->seg_type == S_QUOTED_LITERAL)
			printf("seg_type = S_QUOTED_LITERAL ");
		else if (segment->seg_type == D_QUOTED_LITERAL)
			printf("seg_type = D_QUOTED_LITERAL ");
		else if (segment->seg_type == D_QUOTED_VAR)
			printf("seg_type = D_QUOTED_VAR ");
		printf("\n");
		seg_list = seg_list->next;
	}
}*/

/*void	print_token_list(t_list *list)
{
	t_token	*token;

	while (list)
	{
		token = (t_token *)list->content;*/
		/*printf("token->content = |%s| ", token->content);
		if (token->type == WORD)
			printf("token->type = WORD");
		else if (token->type == PIPE)
			printf("token->type = PIPE");
		else if (token->type == REDIR_APPEND)
			printf("token->type = REDIR_APPEND");
		else if (token->type == REDIR_IN)
			printf("token->type = REDIR_IN");
		else if (token->type == REDIR_OUT)
			printf("token->type = REDIR_OUT");
		else if (token->type == HEREDOC)
			printf("token->type = HEREDOC");
		else if (token->type == AND_OP)
			printf("token->type = AND_OP");
		else if (token->type == OR_OP)
			printf("token->type = OR_OP");
		else if (token->type == LPAREN)
			printf("token->type = LPAREN");
		else if (token->type == RPAREN)
			printf("token->type = RPAREN");
		else if (token->type == TOKEN_EOF)
			printf("token->type = TOKEN_EOF");
		printf("\n");*/
		//print_segment_list(token->segments);
		//printf("====token->result = |%s|====\n\n", token->result);
		/*printf("%s", token->result);
		if (list->next)
			printf(" ");
		list = list->next;
	}
	printf("\n");
}*/

void	parser_test(int argc, char **argv)
{
	t_list	*head;
	t_list	*head2;
	t_ast_node	*root;

	if (argc == 2)
	{
		head = refine_token_list(argv[1]);
		head2 = expand_token_list(head, 0);
		if (!head2)
			return ;
		print_token_list(head2);
		root = build_ast(head2);
		print_ast(root);
		ft_lstclear(&head2, delete_token);
		free_ast(root);
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		parser_test(argc, argv);
	return (0);
}
