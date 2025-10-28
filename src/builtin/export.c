/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:23:41 by helin             #+#    #+#             */
/*   Updated: 2025/10/28 20:06:04 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "stdio.h"
#include "xwarp.h"
#include "utils.h"
#include "libft.h"

/*
* This function handles a single argument for the 'export' command.
* It must correctly distinguish between "VAR" (value=NULL) and "VAR=" (value="").
* It must NOT modify the input 'arg' string.
*
* Returns 0 on success, 1 on invalid identifier.
*/
static int process_export_argument(char *arg, t_shell_data *shell_data)
{
    char *key;
    char *value;
    char *eq_ptr;
    t_env *existing_var;
    int has_equal_sign;

    eq_ptr = ft_strchr(arg, '=');
    has_equal_sign = (eq_ptr != NULL); // Store if '=' was found
    value = NULL;
    key = NULL;

    if (has_equal_sign)
    {
        // Case: "VAR=value" or "VAR="
        // We must allocate a new string for the key to avoid modifying 'arg'.
        key = ft_substr(arg, 0, eq_ptr - arg);
        if (!key)
            return (1); // Malloc error, treat as failure
        value = eq_ptr + 1; // Value is everything after '=' (can be "")
    }
    else
    {
        // Case: "VAR"
        // Key is the whole argument. No value is assigned.
        key = arg;
        value = NULL;
    }

    // Now 'key' is set (either to 'arg' or a new string) and 'value' is set.
    // We can proceed without mutating 'arg'.
    if (!is_valid_identifier(key))
    {
        ft_fprintf(2, "minishell: export: `%s': not a valid identifier\n", arg);
        if (has_equal_sign)
            free(key); // Free the key we allocated with ft_substr
        return (1);
    }

    // The identifier is valid. Find if it already exists.
    existing_var = env_get(shell_data->env_list, key);
    if (existing_var)
    {
        // Variable exists: update it.
        if (value != NULL) // Only update value if one was provided ("VAR=" or "VAR=val")
        {
            free(existing_var->value);
            existing_var->value = xstrdup(value); // xstrdup handles NULL if needed
        }
        // If 'value' is NULL (from "export VAR"), we do nothing to the value,
        // just ensure it's marked for export.
        existing_var->exported = 1;
    }
    else
    {
        // Variable does not exist: add it.
        // We assume env_add_back STRDUPS both key and value internally.
        // This function will correctly add:
        // - "VAR" with value=NULL (if export VAR)
        // - "VAR" with value=""  (if export VAR=)
        env_add_back(&shell_data->env_list, key, value);
    }

    // Clean up the key if we allocated it
    if (has_equal_sign)
        free(key);

    return (0);
}

/*
* The builtin export command.
* Handles exporting variables to the environment.
* Returns 2 for an invalid option, 1 for an invalid identifier, and 0 for success.
* (This function was already correct)
*/
int builtin_export(char **argv, t_shell_data *shell_data)
{
    int i;
    int exit_status;

    i = 1;
    exit_status = 0;
    if (argv[i] == NULL)
    {
        // No arguments: print the sorted environment
        env_print_sorted(shell_data->env_list);
        return (0);
    }
    while (argv[i])
    {
        // First, check for invalid options (e.g., -a, -n)
        // Bash doesn't accept any options for export, just variables.
        if (argv[i][0] == '-' && argv[i][1] != '\0')
        {
            ft_fprintf(2, "minishell: export: %s: invalid option\n", argv[i]);
            // Bash seems to print the whole arg, e.g., "export: -a: invalid option"
            // It also sets status 2
            return (2); // Invalid options immediately return 2
        }

        // If not an option, process it as a variable
        if (process_export_argument(argv[i], shell_data) != 0)
            exit_status = 1; // Set exit status to 1 on identifier error
        i++;
    }
    return (exit_status);
}
