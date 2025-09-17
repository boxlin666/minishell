/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:45:10 by helin             #+#    #+#             */
/*   Updated: 2025/09/07 22:16:21 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <stddef.h>
#include "minishell.h"
#include "env.h"
#include "parser.h"

/**
 * @brief Main entry point for the executor.
 * It orchestrates the entire execution process from command preparation
 * to waiting for child processes.
 * @param cmd_list The head of the command linked list (the pipeline).
 * @param shell_data The main shell data structure.
 * @return The exit status of the last command in the pipeline.
 */
int	executor(t_cmd *cmd_list, t_shell_data *shell_data);

/**
 * @brief The routine that runs inside a forked child process.
 * This function is responsible for setting up I/O and executing a single command.
 * It should never return.
 * @param cmd The specific command this child is responsible for.
 * @param shell_data The main shell data structure.
 */
void	child_routine(t_cmd *cmd, t_shell_data *shell_data, int in_fd, int pipe_fd[2]);

/**
 * @brief Pre-processes the command list to handle all heredocs.
 * This must be done before forking any processes to read user input sequentially.
 * It populates the `heredoc_fd` field in the t_redir structs.
 * @param cmd_list The head of the command list.
 * @param shell_data The main shell data structure.
 * @return 0 on success, or a non-zero error code if interrupted (e.g., by Ctrl+C).
 */
int	prepare_heredocs(t_cmd *cmd_list, t_shell_data *shell_data);

/**
 * @brief Sets up all input and output redirections for a single command.
 * It iterates through the cmd->redirs list, opens files, and updates
 * the cmd->infile and cmd->outfile fields.
 * @param cmd The command to set up.
 * @return 0 on success. If an error occurs (e.g., file not found),
 * it sets cmd->setup_error and returns a non-zero value.
 */
int	setup_redirections(t_cmd *cmd);

/**
 * @brief Handles the special case of a single built-in command (not in a pipe).
 * These built-ins (cd, export, unset, exit) must run in the parent process
 * to affect the shell's state.
 * @param cmd The built-in command to execute.
 * @param shell_data The main shell data structure.
 * @return The exit status of the built-in command.
 */
int	execute_parent_builtin(t_cmd *cmd, t_shell_data *shell_data);

/**
 * @brief Waits for all child processes in a pipeline to complete.
 * It collects their exit statuses and stores the PIDs in the t_cmd struct.
 * @param cmd_list The head of the command list containing the PIDs.
 * @return The exit status of the very last command in the pipeline.
 */
int	wait_for_pipeline(t_cmd *cmd_list);

/**
 * @brief Closes all pipe file descriptors and any opened infile/outfile
 * for a given command list. This is a crucial cleanup step.
 * @param cmd_list The head of the command list.
 */
void	close_all_fds(t_cmd *cmd_list);


t_cmd	*mock_parser(const char *test_case);
char *find_cmd_path(char *cmd, t_env *env_list);
void exec_cmd_simple(char *line, t_env *env_list);

#endif