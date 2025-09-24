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

int	main(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	signal(SIGINT, handle_sigint);
	// clear_shell();
	t_shell_data shell_data;
	shell_data.env_list = env_from_envp(envp);
	// shell_data.is_interactive = isatty(STDIN_FILENO);
	shell_loop(&shell_data);
	return (0);
}
