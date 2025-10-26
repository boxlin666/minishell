/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:45:10 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 22:15:01 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <stddef.h>
#include <sys/types.h>
#include "minishell.h"
#include "env.h"
#include "parser.h" // Provides t_ast_node and t_exec_ctx

/*
** Defines for exit statuses, as required by bash standards.
*/
#define CMD_NOT_FOUND 127
#define CMD_NOT_EXECUTE 126
#define CMD_SIGNAL_BASE 128

/*
** ==========================================================================
** Main Executor Entry Point
** ==========================================================================
*/

/**
 * @brief Main entry point for the executor.
 * It initializes the execution context (t_exec_ctx) and starts
 * the recursive traversal of the AST.
 *
 * @param ast_root    The root of the abstract syntax tree to execute.
 * @param shell_data  The main shell data struct (contains env_list, etc.).
 * @return int        The exit status of the last command executed.
 */
int	executor(t_ast_node *root, t_ast_node *node, t_shell_data *shell_data);

/*
** ==========================================================================
** AST Node Execution Dispatcher
** ==========================================================================
*/

/**
 * @brief The core recursive function of the executor.
 * It acts as a dispatcher, inspecting the node type and calling the
 * appropriate function (e.g., execute_pipeline, execute_group).
 *
 * @param node The AST node to execute.
 * @param ctx  The execution context (t_exec_ctx) carrying I/O FDs,
 * env, and PID list.
 * @return int The exit status of the executed node.
 */
int	execute_node(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);

/*
** ==========================================================================
** Node-Specific Execution Functions
** ==========================================================================
*/

/**
 * @brief Executes a simple command (NODE_CMD).
 * This function is responsible for forking, applying redirections,
 * and calling execve. It also handles built-in commands.
 *
 * @param node The AST node (must be of type NODE_CMD).
 * @param ctx  The execution context.
 * @return int The exit status of the command.
 */
int	execute_simple_command(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);

/**
 * @brief Executes a pipeline (NODE_PIPE).
 * This function recursively handles the left and right sides of a pipe,
 * creating a pipe() and forking for the left and right children.
 *
 * @param node The AST node (must be of type NODE_PIPE).
 * @param ctx  The execution context.
 * @return int The exit status of the *rightmost* command in the pipeline.
 */
int	execute_pipeline(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);

/**
 * @brief Executes a logical operation (NODE_AND or NODE_OR).
 * It executes the left side, then conditionally executes the right side
 * based on the left side's exit status.
 *
 * @param node The AST node (NODE_AND or NODE_OR).
 * @param ctx  The execution context.
 * @return int The exit status of the last command that was executed.
 */
int	execute_logical_op(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);

/**
 * @brief Executes a subshell/group (NODE_GROUP). ⭐️ NEW FUNCTION ⭐️
 * This function forks a new child process to create a subshell environment.
 * It then recursively calls execute_node() on the sub-AST (node->data.group_node)
 * *within* that child process.
 *
 * @param node The AST node (must be of type NODE_GROUP).
 * @param ctx  The execution context.
 * @return int The exit status of the subshell (last command in the group).
 */
int	execute_group(t_ast_node *root, t_ast_node *node, t_exec_ctx *ctx);

/*
** ==========================================================================
** Child Process and Process Management
** ==========================================================================
*/

/**
 * @brief The routine executed by the child process for a simple command.
 * This function is called *after* fork(). It applies redirections
 * (using ctx->in_fd, ctx->out_fd), and then calls execve.
 * It exits and never returns to the main loop.
 *
 * @param cmd        The simple command to execute.
 * @param shell_data The main shell data (for env array).
 * @param ctx        The context (for FDs).
 */
void    child_routine(t_ast_node *root, t_simple_cmd *cmd, t_shell_data *shell_data, int original_fds[2]);

/**
 * @brief Waits for all child processes in the PID list to terminate.
 * This is typically called after a pipeline or at the end of execution.
 *
 * @param pid_list A t_list containing the PIDs of child processes.
 * @return int     The exit status of the *last* PID in the list.
 */
int	wait_for_children(t_list *pid_list);

/*
** ==========================================================================
** Redirection and I/O Handling
** ==========================================================================
*/

/**
 * @brief Traverses the AST to find and execute all here-documents.
 * This must be done *before* any other execution, as the main process
 * needs to read input for all heredocs.
 *
 * @param node       The current AST node to check.
 * @param shell_data The shell data (for env list, for expansion).
 * @return int       0 on success, or a non-zero status on failure (e.g., ctrl-c).
 */
int	prepare_heredocs_ast(t_ast_node *node, t_shell_data *shell_data);

/**
 * @brief Handles all redirections for a given node.
 * This function iterates over node->redirs, opens files (<, >, >>),
 * and updates the ctx->in_fd and ctx->out_fd to the new file descriptors.
 * It saves the original fds in original_fds to be restored later.
 * NOTE: Heredocs (<<) are assumed to be handled already.
 *
 * @param node          The node whose redirections to apply.
 * @param ctx           The context to be modified (in_fd, out_fd).
 * ctx->in_fd and ctx->out_fd before modification.
 * @return int          0 on success, -1 on file opening error (e.g., "no such file").
 */
int setup_node_io(t_ast_node *node, t_exec_ctx *ctx);

/**
 * @brief Restores the original I/O FDs after a command has run.
 * This is the counterpart to setup_node_io. It also closes the
 * file descriptors that were opened by the redirections.
 *
 * @param ctx           The context (in_fd, out_fd) to restore.
 * @param original_fds  The array (e.g., int[2]) containing the FDs to restore.
 */
void	restore_node_io(t_exec_ctx *ctx, int original_fds[2]);

int apply_io_to_process(t_exec_ctx *ctx);
/*
** ==========================================================================
** Command / Path Utilities
** ==========================================================================
*/

/**
 * @brief Finds the full executable path for a given command name.
 * Searches through the PATH environment variable.
 *
 * @param cmd       The command name (e.g., "ls").
 * @param env_list  The environment list to search for PATH.
 * @return char* A dynamically allocated string of the full path,
 * or NULL if not found.
 */
char	*find_cmd_path(char *cmd, t_env *env_list);
int	is_parent_builtin(t_simple_cmd *cmd_node);
void    add_fd_to_close_list(t_exec_ctx *ctx, int fd);
void    close_all_fds(t_exec_ctx *ctx);
#endif
