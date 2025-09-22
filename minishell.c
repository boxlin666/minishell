/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 15:27:51 by helin             #+#    #+#             */
/*   Updated: 2025/09/21 22:52:28 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "executor.h"
#include "minishell.h"
#include "lexer.h"
#include "parser.h"
#include "signals.h"
#include "libft.h"
#include <stdio.h>

/*
int	main(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	signal(SIGINT, handle_sigint);
	// clear_shell();
	shell_loop(envp);
	return (0);
}
*/
void	print_segment_list(t_list *seg_list)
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
}
// Your main test function
void	print_token_list(t_list *list)
{
	t_token	*token;

	while (list)
	{
		token = (t_token *)list->content;
		printf("token->content = |%s| ", token->content);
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
		printf("\n");
		// print_segment_list(token->segments);
		// printf("====token->result = %s====\n", token->result);
		// printf("\n\n");
		list = list->next;
	}
}

int main(int argc, char **argv, char **envp)
{
	// clear_shell();
	t_shell_data shell_data;
	shell_data.env_list = env_from_envp(envp);
	// shell_data.is_interactive = isatty(STDIN_FILENO);
	t_list	*head;
	t_list	*head2;
	t_ast_node *ast_root;
	int	exit_code;

	if (argc == 2)
	{
		exit_code = 13145;
		head = refine_token_list(argv[1]);
		head2 = expand_token_list(head, exit_code);
		if (!head2)
			return 0;
		print_token_list(head2);
		ast_root = build_ast(head2);
		print_ast(ast_root);
		executor(ast_root, &shell_data);
	}
	return (0);
}

/*
int	main(int argc, char **argv, char **envp)
{
	t_cmd	*cmd_list;
    (void)argc;
    (void)argv;
	t_shell_data shell_data; // Initialize this as needed
	shell_data.env_list = env_from_envp(envp);
	// Test a simple command
	printf("--- Testing 'ls' ---\n");
	cmd_list = mock_parser("ls");
	executor(cmd_list, &shell_data);
	printf("--- Testing 'pwd' ---\n");
	cmd_list = mock_parser("pwd");
	executor(cmd_list, &shell_data);
	// Remember to free the cmd_list here in a real scenario
	// Test a pipeline
	printf("\n--- Testing 'pipe' ---\n");
	cmd_list = mock_parser("pipe");
	executor(cmd_list, &shell_data);
	// Remember to free
	// Test redirections
	printf("\n--- Testing 'redir' ---\n");
	cmd_list = mock_parser("redir");
	executor(cmd_list, &shell_data);
	// Remember to free
	// Test heredoc
	printf("\n--- Testing 'heredoc' ---\n");
	cmd_list = mock_parser("heredoc");
	executor(cmd_list, &shell_data);
	return (0);
}
*/
