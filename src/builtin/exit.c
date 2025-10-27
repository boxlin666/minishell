/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:22:01 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 20:34:31 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "utils.h"
#include "signals.h"
#include <stdio.h>
#include <stdlib.h>

/*
** is_valid_exit_arg
** A helper function you would need to implement.
**
** @param arg: The string argument to check.
** @param exit_code_ptr: A pointer to a long where the converted number will be stored.
**
** Checks if a string is a valid number (e.g., "123", "-42", "+100").
** It should handle potential overflows (numbers larger than LLONG_MAX/LLONG_MIN).
** Returns 1 if the string is a valid number and conversion is successful.
** Returns 0 otherwise.
*/
int is_valid_exit_arg(const char *arg, long *value);

/*
** builtin_exit
** Implements the 'exit' built-in command for the minishell.
**
** @param argv: The command arguments array, where argv[0] is "exit".
**
** This function handles the standard behavior of the exit command:
** - `exit`: Exits with the status of the last command (`shell_data->exit_status`).
** - `exit [numeric]`: Exits with the provided numeric code (wrapped to 0-255).
** - `exit [non-numeric]`: Prints an error and exits with status 255.
** - `exit [numeric] [anything]`: Prints "too many arguments", does not exit,
** and returns 1.
*/
int builtin_exit(t_ast_node *node, char **argv, t_exec_ctx *ctx, int original_fds[2])
{
    long exit_code;
    // In an interactive shell, "exit" is typically printed to the terminal
    // as soon as the command is entered.
    if (ctx->shell_data->is_interactive)
        ft_putstr_fd("exit\n", STDOUT_FILENO);
    // Case 1: No arguments are provided ("exit").
    // The shell should exit with the status code of the last executed command.
    if (argv[1] == NULL)
    {
        if (original_fds[0] >= 0)
            dup2(original_fds[0], STDIN_FILENO);
        if (original_fds[1] >= 0)
            dup2(original_fds[1], STDOUT_FILENO);
        if (original_fds[0] >= 0) 
            close(original_fds[0]);
        if (original_fds[1] >= 0)
            close(original_fds[1]);
        free_ast(node);
	    free_env_list(ctx->shell_data->env_list);
        ft_lstclear(ctx->pid_list, NULL);
        exit(ctx->shell_data->exit_status);
    }
    // Case 2: One or more arguments are provided.
    // We must first validate if the first argument is a number.
    if (!is_valid_exit_arg(argv[1], &exit_code))
    {
        if (original_fds[0] >= 0)
            dup2(original_fds[0], STDIN_FILENO);
        if (original_fds[1] >= 0)
            dup2(original_fds[1], STDOUT_FILENO);
        if (original_fds[0] >= 0) 
            close(original_fds[0]);
        if (original_fds[1] >= 0)
            close(original_fds[1]);
        // If it's not a numeric argument, print an error to stderr
        // and exit with status 255, which is bash's standard behavior.
        ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
        ft_putstr_fd(argv[1], STDERR_FILENO);
        ft_putstr_fd(": numeric argument required\n", STDERR_FILENO);
        free_ast(node);
    	free_env_list(ctx->shell_data->env_list);
        exit(2);
    }

    // At this point, we know argv[1] is a valid number.
    // Now, we check if there are too many arguments.
    if (argv[2] != NULL)
    {
        // If a second argument exists, print an error, set the exit status
        // to 1 (indicating failure), but DO NOT exit the shell.
        ft_putstr_fd("minishell: exit: too many arguments\n", STDERR_FILENO);
        ctx->shell_data->exit_status = 1;
        return (ctx->shell_data->exit_status);
    }
    if (original_fds[0] >= 0)
        dup2(original_fds[0], STDIN_FILENO);
    if (original_fds[1] >= 0)
        dup2(original_fds[1], STDOUT_FILENO);
    if (original_fds[0] >= 0) 
        close(original_fds[0]);
    if (original_fds[1] >= 0)
        close(original_fds[1]);
    // Case 3: Exactly one argument is provided, and it is numeric.
    // We cast the exit code to an unsigned char to ensure it is within
    // the valid 0-255 range, then exit.
    ctx->shell_data->exit_status = (unsigned char)exit_code;
    free_ast(node);
	free_env_list(ctx->shell_data->env_list);
    exit(ctx->shell_data->exit_status);
    // This part of the code is unreachable because exit() terminates the program.
    // It's here to satisfy function return type requirements, but can be omitted
    // as the logic never reaches it.
    return (0);
}
