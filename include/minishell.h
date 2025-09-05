/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 17:15:55 by helin             #+#    #+#             */
/*   Updated: 2025/09/05 20:08:48 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

#include <stddef.h>
#include "env.h"
#include "executor.h"
#include "signals.h"
#include <stdbool.h>

/**
 * @struct s_shell_data
 * @brief the context of shell, which saves 
 * env variables, state and configurations
 */
typedef struct s_shell_data
{
	t_env	*env_list;       /**< the node list of env variables */
	bool 	is_interactive;  /**< is interactive or not */
	char	*pwd;            /**< current working dir */
	char	*oldpwd;         /**< last working dir */

	int		heredoc_count;   /**< the count of heredoc */

	/* to expand */
}	t_shell_data;

char	*read_input(void);
void	shell_loop(char **envp);
#endif