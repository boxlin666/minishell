/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 15:29:06 by helin             #+#    #+#             */
/*   Updated: 2025/09/27 20:07:33 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "minishell.h"
# include "env.h"

typedef struct s_builtin
{
    const char  *name;  
    int         (*func)(char **argv, t_shell_data *shell_data); 
}   t_builtin;

/* echo - print parametres to stdout */
int	builtin_echo(char **argv, t_shell_data *shell_data);

/* cd - switch to current working_dir */
int	builtin_cd(char **argv, t_shell_data *shell_data);

/* pwd - print current working_dir */
int	builtin_pwd(char **argv, t_shell_data *shell_data);

/* export - add or modify env variables */
int	builtin_export(char **argv, t_shell_data *shell_data);

/* unset - delete env variables  */
int	builtin_unset(char **argv, t_shell_data *shell_data);

/* env - display all env variables */
int	builtin_env(char **argv, t_shell_data *shell_data);

/* exit - exit minishell */
int	builtin_exit(char **argv, t_shell_data *shell_data);

int is_builtin(const char *cmd);

int exec_builtin(char **argv, t_shell_data *shell_data);

#endif