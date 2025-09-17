/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 17:04:05 by helin             #+#    #+#             */
/*   Updated: 2025/09/07 22:01:18 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "executor.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>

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

/**
 * @brief  main loop of minishell
 *
 * @param  envp: environment variable 
 */
void	shell_loop(char **envp)
{
	char	*line;
	t_env	*env_list;

	env_list = env_from_envp(envp);
	while (1)
	{
		line = read_input();
		if (!line)
			break ;
		// 执行解析和执行逻辑
        // TODO: lexer_line    
    
		// TODO: Parsing
		
        // TODO: exec_cmd

		exec_cmd_simple(line, env_list);
		free(line);
	}
	clear_history();
}
