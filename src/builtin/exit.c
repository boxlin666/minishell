/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:22:01 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 21:08:01 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "signals.h"
#include "utils.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>

int			is_valid_exit_arg(const char *arg, long *value);

static void	restore_original_fds(int original_fds[2])
{
	if (original_fds[0] >= 0)
		dup2(original_fds[0], STDIN_FILENO);
	if (original_fds[1] >= 0)
		dup2(original_fds[1], STDOUT_FILENO);
	if (original_fds[0] >= 0)
		close(original_fds[0]);
	if (original_fds[1] >= 0)
		close(original_fds[1]);
}

static void	handle_exit_no_args(t_ast_node *node, t_exec_ctx *ctx,
		int original_fds[2])
{
	restore_original_fds(original_fds);
	free_ast(node);
	free_env_list(ctx->shell_data->env_list);
	ft_lstclear(ctx->pid_list, NULL);
	rl_clear_history();
	if (ctx->shell_data->current_pwd)
		free(ctx->shell_data->current_pwd);
	exit(ctx->shell_data->exit_status);
}

static void	handle_exit_invalid_arg(t_ast_node *node, t_exec_ctx *ctx,
		char *arg, int original_fds[2])
{
	restore_original_fds(original_fds);
	ft_fprintf(2, "minishell: exit: %s: numeric argument required\n", arg);
	free_ast(node);
	free_env_list(ctx->shell_data->env_list);
	ft_lstclear(ctx->pid_list, NULL);
	rl_clear_history();
	if (ctx->shell_data->current_pwd)
		free(ctx->shell_data->current_pwd);
	exit(2);
}

static void	handle_exit_valid_arg(t_ast_node *node, t_exec_ctx *ctx,
		int original_fds[2], long exit_code)
{
	restore_original_fds(original_fds);
	ctx->shell_data->exit_status = (unsigned char)exit_code;
	free_ast(node);
	free_env_list(ctx->shell_data->env_list);
	ft_lstclear(ctx->pid_list, NULL);
	rl_clear_history();
	if (ctx->shell_data->current_pwd)
		free(ctx->shell_data->current_pwd);
	exit(ctx->shell_data->exit_status);
}

/**
 * @brief Executes the 'exit' builtin command.
 *
 * Handles shell termination, printing "exit" in interactive mode.
 * It validates the exit argument (if provided) and calls specific
 * helper functions (handle_exit_...) to perform the cleanup and exit.
 *
 * @param node         The AST root node (for cleanup).
 * @param argv         The command's argument vector.
 * @param ctx          The execution context (for cleanup).
 * @param original_fds The original std_in/std_out (for cleanup).
 * @return Does not return on success. Returns 1 on "too many arguments" error.
 */
int	builtin_exit(t_ast_node *node, char **argv, t_exec_ctx *ctx,
		int original_fds[2])
{
	long	exit_code;

	if (ctx->shell_data->is_interactive)
		ft_putstr_fd("exit\n", STDOUT_FILENO);
	if (argv[1] == NULL)
		handle_exit_no_args(node, ctx, original_fds);
	if (!is_valid_exit_arg(argv[1], &exit_code))
		handle_exit_invalid_arg(node, ctx, argv[1], original_fds);
	if (argv[2] != NULL)
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", STDERR_FILENO);
		ctx->shell_data->exit_status = 1;
		return (ctx->shell_data->exit_status);
	}
	handle_exit_valid_arg(node, ctx, original_fds, exit_code);
	return (0);
}
