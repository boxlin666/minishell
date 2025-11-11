/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 15:27:51 by helin             #+#    #+#             */
/*   Updated: 2025/11/11 16:49:49 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "executor.h"
#include "lexer.h"
#include "libft.h"
#include "minishell.h"
#include "parser.h"
#include "signals.h"
#include "utils.h"
#include <linux/limits.h>

int	init_shell_data(t_shell_data *shell_data, char **envp)
{
	shell_data->current_pwd = getcwd(NULL, 0);
	if (shell_data->current_pwd == NULL)
	{
		perror("minishell: init: getcwd error");
		return (1);
	}
	shell_data->env_list = env_from_envp(envp);
	shell_data->exit_status = 0;
	return (0);
}

int	main(int argc, char **argv, char **envp)
{
	t_shell_data	shell_data;
	char			*line;

	if (isatty(STDIN_FILENO) == false || isatty(STDOUT_FILENO) == false)
		return (ft_putstr_fd("no valid command\n", 2), 2);
	if (init_shell_data(&shell_data, envp))
		return (1);
	if (argc > 1 && ft_strcmp(argv[1], "-c") == 0)
	{
		shell_data.is_interactive = false;
		if (argc == 2)
			return (ft_fprintf
				(2, "minishell: -c: option requires an argument\n"), 2);
		line = join_argv(argc, argv);
		shell_data.exit_status = execute_command(line, &shell_data);
		free_env_list(shell_data.env_list);
		return (shell_data.exit_status);
	}
	shell_data.is_interactive = isatty(STDIN_FILENO);
	if (shell_data.is_interactive)
		setup_signal_interactive();
	shell_loop(&shell_data);
	free_env_list(shell_data.env_list);
	return (shell_data.exit_status);
}
