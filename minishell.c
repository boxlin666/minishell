/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 15:27:51 by helin             #+#    #+#             */
/*   Updated: 2025/09/08 22:04:25 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "executor.h"
#include "minishell.h"
#include "parser.h"
#include "signals.h"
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

// Your main test function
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
