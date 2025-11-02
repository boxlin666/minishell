/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 15:27:51 by helin             #+#    #+#             */
/*   Updated: 2025/11/02 19:22:26 by yanzhao          ###   ########.fr       */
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
#include "signals.h"

int	main(int argc, char **argv, char **envp)
{
	t_shell_data	shell_data;
	char			*line;

	if (isatty(STDIN_FILENO) == false || isatty(STDOUT_FILENO) == false)
		return (ft_putstr_fd("no valid command\n", 2), 2);
	shell_data.env_list = env_from_envp(envp);
	shell_data.exit_status = 0;
	if (argc > 1 && ft_strcmp(argv[1], "-c") == 0)
	{
		shell_data.is_interactive = false;
		if (argc == 2)
			return (ft_fprintf
				(2, "minishell: -c: option requires an argument\n"), 2);
		line = join_argv(argc, argv);
		shell_data.exit_status = execute_command(line, &shell_data);
		free(line);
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
