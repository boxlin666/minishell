/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_test.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 23:27:53 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/21 22:10:47 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "builtin.h"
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

void	free_env_list(t_env *env_list)
{
	t_env	*next_env_list;

	if (!env_list)
		return ;
	while (env_list)
	{
		free(env_list->key);
		free(env_list->value);
		next_env_list = env_list->next;
		free(env_list);
		env_list = next_env_list;
	}
}

void	parser_test(int argc, char **argv, char **envp) 
{ 
	t_shell_data shell_data; t_list *head; 
	t_list *head2;
	t_list *head3;
	t_list *head4;
	t_ast_node *root;
	char *argv_list[] = {
	"export",
	"VAR=var",
	"A=a",
	"B=b",
	"EMPTY_VAR=empty_var",
	"SPACE_VAR=space_var",
	"_LILOU=lilou",
	"SPECIAL=a b c",
	"EMPTY=",
	NULL};

	if (argc == 2) 
	{ 
		char *argv_copy[10];
		for (int i = 0; argv_list[i]; i++)
			argv_copy[i] = strdup(argv_list[i]);
		argv_copy[9] = NULL;
		shell_data.env_list = env_from_envp(envp); 
		builtin_export(argv_copy, &shell_data); 
		head = refine_token_list(argv[1]);
		head2 = expand_token_list(head, 0, &shell_data);
		if (!head2)
		{
			for (int i = 0; argv_copy[i]; i++)
				free(argv_copy[i]);
			free_env_list(shell_data.env_list);
			return ;
		}
		head3 = expand_globbing(head2);
		if (!head3)
		{
			for (int i = 0; argv_copy[i]; i++)
				free(argv_copy[i]);
			free_env_list(shell_data.env_list);
			return ;
		}
		head4 = remove_empty_token(head3);
		if (!head4)
		{
			for (int i = 0; argv_copy[i]; i++)
				free(argv_copy[i]);
			free_env_list(shell_data.env_list);
			return ;
		}
		print_token_list(head4); 
		root = build_ast(head4);
		print_ast(root);
		ft_lstclear(&head4, delete_token); 
		for (int i = 0; argv_copy[i]; i++)
			free(argv_copy[i]);
		free_env_list(shell_data.env_list);
		free_ast(root);
	}
}

int	main(int argc, char **argv, char **envp)
{
	if (argc == 2)
		parser_test(argc, argv, envp);
	return (0);
}
