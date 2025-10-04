/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 17:04:05 by helin             #+#    #+#             */
/*   Updated: 2025/10/02 22:38:45 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "executor.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>

extern volatile sig_atomic_t g_exit_status;
/**
 * read_input - Displays a prompt and reads user input from the terminal.
 *
 * Return value:
 *   - On success: returns the user input string (caller must free it).
 *   - On EOF (e.g., Ctrl+D): returns NULL,
	caller should terminate the main loop.
 *
 * Notes:
 *   - Automatically handles Ctrl+D input;
 *   - Non-empty input is automatically added to the history;
 *   - Caller is responsible for freeing the returned string;
 */

char	*read_input(void)
{
	char	*line;

	line = readline("minishell$ ");
	if (!line)
	{
		printf("exit\n");
		return (NULL);
	}
	if (*line)
		add_history(line);
	return (line);
}

int execute_command(char *line, t_shell_data *shell_data)
{
	t_list		*head;
	t_list		*head2;
	t_ast_node	*ast_root;
	int			status;

	head = refine_token_list(line);
	head2 = expand_token_list(head, g_exit_status);
	ast_root = build_ast(head2);
	// print_ast(ast_root);
	status = executor(ast_root, shell_data);
	if(head2)
		ft_lstclear(&head2, delete_token);
	free_ast(ast_root);
	return (status);
}

/**
 * @brief  main loop of minishell
 *
 * @param  envp: environment variable 
 */
void	shell_loop(t_shell_data *shell_data)
{
	char	*line;
	
	while (1)
	{
		line = read_input();
		if (!line)
			break ;
		g_exit_status = execute_command(line, shell_data);
		free(line);
	}
	env_clear(&shell_data->env_list);
	clear_history();
}
