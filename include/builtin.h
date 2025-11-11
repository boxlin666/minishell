/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 15:29:06 by helin             #+#    #+#             */
/*   Updated: 2025/11/11 16:48:57 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "env.h"
# include "minishell.h"
# include "parser.h"

/* echo - print parametres to stdout */
int		builtin_echo(char **argv);

/* cd - switch to current working_dir */
int		builtin_cd(char **argv, t_shell_data *shell_data);
int		update_env_after_cd(t_shell_data *shell_data, char *old_pwd_val,
			char *target_path);
char	*get_old_pwd_source(t_shell_data *shell_data);
/* pwd - print current working_dir */
int		builtin_pwd(t_shell_data *shell_data);

/* export - add or modify env variables */
int		builtin_export(char **argv, t_shell_data *shell_data);

/* unset - delete env variables  */
int		builtin_unset(char **argv, t_shell_data *shell_data);

/* env - display all env variables */
int		builtin_env(char **argv, t_exec_ctx *ctx);

/* exit - exit minishell */
int		builtin_exit(t_ast_node *node, char **argv, t_exec_ctx *ctx,
			int original_fds[2]);

int		is_builtin(const char *cmd);

int		exec_builtin(t_ast_node *node, char **argv, t_exec_ctx *ctx,
			int original_fds[2]);

#endif
