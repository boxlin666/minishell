/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 17:04:05 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 21:02:51 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"
#include "minishell.h"
#include "signals.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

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
 * @brief Reads the next line of input for the shell.
 *
 * This function handles both interactive mode (using read_input)
 * and non-interactive mode (using get_next_line and trimming
 * the newline).
 *
 * @param shell_data The main shell data (to check is_interactive).
 * @return A newly allocated line string, or NULL on EOF.
 */
static char	*get_next_shell_line(t_shell_data *shell_data)
{
	char	*line;
	char	*raw_line;

	if (shell_data->is_interactive)
		line = read_input();
	else
	{
		raw_line = get_next_line(STDIN_FILENO);
		if (raw_line)
		{
			line = ft_strtrim(raw_line, "\n");
			free(raw_line);
		}
		else
			line = NULL;
	}
	return (line);
}

/**
 * @brief Processes a single iteration of the shell loop.
 *
 * Reads input, checks for global signals (like SIGINT),
 * executes the command if a line is received, and frees the line.
 *
 * @param shell_data The main shell data structure.
 * @return 1 to continue the loop, 0 to break (on EOF).
 */
static int	process_shell_iteration(t_shell_data *shell_data)
{
	char	*line;

	line = get_next_shell_line(shell_data);
	if (g_signal == SIGINT)
	{
		g_signal = 0;
		shell_data->exit_status = 130;
	}
	if (!line)
		return (0);
	shell_data->exit_status = execute_command(line, shell_data);
	return (1);
}

/**
 * @brief Main loop of minishell.
 *
 * Sets up interactive signals, then continuously processes
 * shell iterations (read/execute) until EOF is received.
 * Performs final cleanup.
 *
 * @param shell_data The main shell data structure.
 */
void	shell_loop(t_shell_data *shell_data)
{
	setup_signal_interactive();
	while (1)
	{
		if (process_shell_iteration(shell_data) == 0)
			break ;
	}
	env_clear(&shell_data->env_list);
	if (shell_data->is_interactive)
		rl_clear_history();
	if (shell_data->current_pwd)
		free(shell_data->current_pwd);
}
