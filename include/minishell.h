/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 17:15:55 by helin             #+#    #+#             */
/*   Updated: 2025/10/23 14:48:24 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "env.h"
# include "signals.h"
# include <stdbool.h>
# include <stddef.h>

/**
 * @struct s_shell_data
 * @brief the context of shell, which saves
 * env variables, state and configurations
 */
typedef struct s_shell_data
{
	t_env *env_list;     /**< the node list of env variables */
	bool is_interactive; /**< is interactive or not */
	int heredoc_count; /**< the count of heredoc */
	int	exit_status;
	/* to expand */
}		t_shell_data;

char	*read_input(void);
int		execute_command(char *line, t_shell_data *shell_data);
void	shell_loop(t_shell_data *shell_data);
#endif