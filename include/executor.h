/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:45:10 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 12:38:30 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <stddef.h>
#include "minishell.h"
#include "env.h"
#include "lexer.h"
#include "parser.h"

#define CMD_NOT_FOUND 127
#define CMD_NOT_EXECUTE 126

int setup_redirections(t_simple_cmd *cmd);
int executor(t_ast_node *ast_root, t_shell_data *shell_data);
int wait_for_children(t_list *pid_list);
int execute_node(t_ast_node *node, t_shell_data *shell_data, t_list **pid_list);
int execute_simple_command(t_simple_cmd *cmd, t_shell_data *shell_data, t_list **pid_list);
void child_routine(t_simple_cmd *cmd, t_shell_data *shell_data);
int prepare_heredocs_ast(t_ast_node *node, t_shell_data *shell_data);
char *find_cmd_path(char *cmd, t_env *env_list);
void    print_simple_cmd(t_simple_cmd *cmd, int index);
void	close_cmd_fds(t_simple_cmd *cmd);
int	apply_redirections(t_simple_cmd *cmd);
void flatten_pipeline(t_ast_node *node, t_list **cmd_list);
int  execute_pipeline(t_list *cmd_list, t_shell_data *shell_data, t_list **pid_list);
#endif
