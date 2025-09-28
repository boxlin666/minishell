/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 15:27:51 by helin             #+#    #+#             */
/*   Updated: 2025/09/27 20:13:37 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "executor.h"
#include "minishell.h"
#include "lexer.h"
#include "parser.h"
#include "signals.h"
#include "libft.h"
#include "utils.h"
extern volatile sig_atomic_t g_exit_status;

int	main(int argc, char **argv, char **envp)
{
	char *line;
	signal(SIGINT, handle_sigint);
	// clear_shell();
	t_shell_data shell_data;
	shell_data.env_list = env_from_envp(envp);
	// shell_data.is_interactive = isatty(STDIN_FILENO);
	if (isatty(STDIN_FILENO))
	{
		shell_data.is_interactive = true;
	}
	else
	{
		shell_data.is_interactive = false;
	}
	if(argc > 2 && ft_strcmp(argv[1], "-c") == 0)
	{
		line = join_argv(argc, argv);
		shell_data.is_interactive = false;
		g_exit_status = execute_command(line, &shell_data);
		free(line);
		return (g_exit_status);
	}
	else
		shell_loop(&shell_data);
	return (g_exit_status);
}
