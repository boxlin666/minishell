/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:23:41 by helin             #+#    #+#             */
/*   Updated: 2025/10/10 13:41:27 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "stdio.h"
#include "xwarp.h"
#include "utils.h"
#include "libft.h"

/*
* Processes a single argument for the export command.
* It parses the key and value, validates the identifier, and updates the environment.
* Returns 1 if the identifier is invalid, 0 otherwise.
*/
static int process_export_argument(char *arg, t_shell_data *shell_data)
{
    char *key;
    char *value;
    char *eq_ptr;
    t_env *existing_var;

    eq_ptr = ft_strchr(arg, '=');
    key = arg;
    if (eq_ptr)
        *eq_ptr = '\0'; // Temporarily split the string to isolate the key
    if (!is_valid_identifier(key))
    {
        if (eq_ptr)
            *eq_ptr = '='; // Restore the string before printing the error
        ft_fprintf(2, "minishell: export: `%s': not a valid identifier\n", arg);
        return (1);
    }
    // If we are here, the identifier is valid.
    value = NULL;
    if (eq_ptr)
        value = eq_ptr + 1; // Now we can safely get the value pointer
    existing_var = env_get(shell_data->env_list, key);
    if (existing_var)
    {
        if (value)
        {
            free(existing_var->value);
            existing_var->value = xstrdup(value);
        }
        existing_var->exported = 1;
    }
    else
        env_add_back(&shell_data->env_list, key, value);
    if (eq_ptr)
        *eq_ptr = '='; // Restore the original string before leaving the function
    return (0);
}

/*
* The builtin export command.
* Handles exporting variables to the environment.
* Returns 2 for an invalid option, 1 for an invalid identifier, and 0 for success.
*/
int builtin_export(char **argv, t_shell_data *shell_data)
{
    int i;
    int exit_status;

    i = 1;
    exit_status = 0;
    if (argv[i] == NULL)
    {
        env_print_sorted(shell_data->env_list);
        return (0);
    }
    while (argv[i])
    {
        // First, check for invalid options (e.g., -a, -n)
        if (argv[i][0] == '-' && argv[i][1] != '\0')
        {
            ft_fprintf(2, "minishell: export: -%c: invalid option\n", argv[i][1]);
            return (2); // Invalid options immediately return 2
        }
        // If not an option, process it as a variable
        if (process_export_argument(argv[i], shell_data) != 0)
            exit_status = 1; // Set exit status to 1 on identifier error
        i++;
    }
    return (exit_status);
}
