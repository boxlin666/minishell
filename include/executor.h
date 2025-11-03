/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:45:10 by helin             #+#    #+#             */
/*   Updated: 2025/11/03 15:24:59 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
# define EXECUTOR_H

# include "env.h"
# include "minishell.h"
# include "parser.h"
# include <stddef.h>
# include <sys/types.h>

# define CMD_NOT_FOUND 127
# define CMD_NOT_EXECUTE 126
# define CMD_SIGNAL_BASE 128

int		executor(t_ast_node *root, t_ast_node *node, t_shell_data *shell_data);
int		execute_node(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);
int		execute_simple_command(t_ast_node *root, t_ast_node *node,
			t_exec_ctx *ctx);
int		execute_pipeline(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);
int		execute_logical_op(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);
int		execute_group(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);
void	child_routine(t_ast_node *root, t_simple_cmd *cmd, t_exec_ctx *ctx,
			int original_fds[2]);
int		wait_for_children(t_list *pid_list);
int		prepare_heredocs_ast(t_ast_node *ast_root,
			t_ast_node *node, t_shell_data *shell_data);
int		setup_node_io(t_ast_node *node, t_exec_ctx *ctx);
void	restore_node_io(t_exec_ctx *ctx, int original_fds[2]);
int		apply_io_to_process(t_exec_ctx *ctx);
char	*find_cmd_path(char *cmd, t_env *env_list);
int		is_parent_builtin(t_simple_cmd *cmd_node);
void	add_fd_to_close_list(t_exec_ctx *ctx, int fd);
void	close_all_fds(t_exec_ctx *ctx);
void	run_heredoc_loop(t_ast_node *node, int pipe_write_fd, t_redir *redir,
			t_shell_data *shell_data);
void	clean_up_inherited_ressource(t_ast_node *node, t_exec_ctx *ctx);
void	free_envp(char **envp);
void	handle_non_zero_exit_code(int exit_code, char *path, t_ast_node *node,
			t_exec_ctx *ctx);
void	close_ast_root_fds(t_ast_node *root);
#endif
