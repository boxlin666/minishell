/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 15:27:51 by helin             #+#    #+#             */
/*   Updated: 2025/10/04 18:32:43 by helin            ###   ########.fr       */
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

int main(int argc, char **argv, char **envp)
{
    t_shell_data    shell_data;
    char            *line;

    shell_data.env_list = env_from_envp(envp);

    if (argc > 1 && ft_strcmp(argv[1], "-c") == 0)
    {
        shell_data.is_interactive = false;
        if (argc == 2)
        {
            ft_fprintf(2, "minishell: -c: option requires an argument\n");
            return (2);
		}      
        line = join_argv(argc, argv);
        g_exit_status = execute_command(line, &shell_data);
        free(line);
        return (g_exit_status);
    }
    shell_data.is_interactive = isatty(STDIN_FILENO);
    if (shell_data.is_interactive)
        setup_sigaction_struct();
    shell_loop(&shell_data);
    return (g_exit_status);
}
