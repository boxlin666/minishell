/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:22:01 by helin             #+#    #+#             */
/*   Updated: 2025/09/27 20:14:59 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "utils.h"
#include "signals.h"
#include <stdio.h>
#include <stdlib.h>

extern volatile sig_atomic_t g_exit_status;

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
** - `exit`: Exits with the status of the last command (`g_exit_status`).
** - `exit [numeric]`: Exits with the provided numeric code (wrapped to 0-255).
** - `exit [non-numeric]`: Prints an error and exits with status 255.
** - `exit [numeric] [anything]`: Prints "too many arguments", does not exit,
** and returns 1.
*/
int builtin_exit(char **argv, t_shell_data *shell_data)
{
    long exit_code;
    // In an interactive shell, "exit" is typically printed to the terminal
    // as soon as the command is entered.
    if (shell_data->is_interactive)
        ft_putstr_fd("exit\n", STDOUT_FILENO);
    // Case 1: No arguments are provided ("exit").
    // The shell should exit with the status code of the last executed command.
    if (argv[1] == NULL)
    {
        exit(g_exit_status);
    }
    
    // Case 2: One or more arguments are provided.
    // We must first validate if the first argument is a number.
    if (!is_valid_exit_arg(argv[1], &exit_code))
    {
        // If it's not a numeric argument, print an error to stderr
        // and exit with status 255, which is bash's standard behavior.
        ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
        ft_putstr_fd(argv[1], STDERR_FILENO);
        ft_putstr_fd(": numeric argument required\n", STDERR_FILENO);
        exit(255);
    }

    // At this point, we know argv[1] is a valid number.
    // Now, we check if there are too many arguments.
    if (argv[2] != NULL)
    {
        // If a second argument exists, print an error, set the exit status
        // to 1 (indicating failure), but DO NOT exit the shell.
        ft_putstr_fd("minishell: exit: too many arguments\n", STDERR_FILENO);
        g_exit_status = 1;
        return (g_exit_status);
    }
    
    // Case 3: Exactly one argument is provided, and it is numeric.
    // We cast the exit code to an unsigned char to ensure it is within
    // the valid 0-255 range, then exit.
    g_exit_status = (unsigned char)exit_code;
    exit(g_exit_status);

    // This part of the code is unreachable because exit() terminates the program.
    // It's here to satisfy function return type requirements, but can be omitted
    // as the logic never reaches it.
    return (0);
}