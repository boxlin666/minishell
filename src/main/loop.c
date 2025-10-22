/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 17:04:05 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 19:05:40 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "executor.h"
#include "libft.h"
#include "signals.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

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

int	is_empty_cmd_line(t_list *head)
{
	t_token	*token_struct;

	token_struct = (t_token *)head->content;
	if (token_struct->type == TOKEN_EOF)
		return (1);
	return (0);
}

int execute_command(char *line, t_shell_data *shell_data)
{
	t_list		*head;
	t_list		*head2;
	t_list		*head3;
	t_list		*head4;
	t_ast_node	*ast_root;
	int			status;

	head = refine_token_list(line);
	if (!head)
		return (2);
	head2 = expand_token_list(head, g_exit_status, shell_data);
	if (!head2)
		return (2);
	head3 = expand_globbing(head2);
	if (!head3)
		return (ft_lstclear(&head3, delete_token), 2);
	head4 = remove_empty_token(head3);
	if (is_empty_cmd_line(head4))
	{
		return (ft_lstclear(&head4, delete_token), 0);
	}
		//print_token_list(head4);
	ast_root = build_ast(head4);
	if (ast_root)
    {
        if (prepare_heredocs_ast(ast_root, shell_data) != 0)
        {
            // 如果 heredoc 被 Ctrl+C 中断，需要处理错误
            // 这里可以根据项目要求返回特定状态码或进行清理
            free_ast(ast_root);
            ft_lstclear(&head4, delete_token);
            return (130); // 130 is the typical exit code for Ctrl+C
        }
    }
	else
	{
		ft_lstclear(&head4, delete_token);
		return 2;
	}
	// print_ast(ast_root);
	status = executor(ast_root, shell_data);
	if(head4)
		ft_lstclear(&head4, delete_token);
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

	line = NULL;
	setup_signal_interactive();
	while (1)
	{
		if(shell_data->is_interactive)
			line = read_input();
		else
		{
			char *raw_line;
			raw_line = get_next_line(STDIN_FILENO);
			if(raw_line)
			{
				line = ft_strtrim(raw_line, "\n");
				free(raw_line);
			}
			else
				line = NULL;
		}
		if (g_signal == SIGINT)
		{
			g_signal = 0;
			g_exit_status = 130;
			free(line);
			line = NULL;
			continue ;
		}
		if(!line)
			break;
		g_exit_status = execute_command(line, shell_data);
		free(line);
		line = NULL;
	}
	env_clear(&shell_data->env_list);
	clear_history();
}
