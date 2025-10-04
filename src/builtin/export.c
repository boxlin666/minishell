/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:23:41 by helin             #+#    #+#             */
/*   Updated: 2025/10/02 21:34:39 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "stdio.h"
#include "xwarp.h"
#include "utils.h"
#include "libft.h"

int	builtin_export(char **argv, t_shell_data *shell_data)
{
    int i = 1;
    int exit_status = 0;

    if(argv[i] == NULL)
    {
        env_print_sorted(shell_data->env_list);
        return 0;
    }

    while(argv[i])
    {
        char *eq_ptr = ft_strchr(argv[i], '=');
        char *key;
        char *value = NULL;
        
        if(eq_ptr)
        {
            *eq_ptr = '\0';
            key = argv[i];
            value = eq_ptr + 1;
        }
        else
        {
            key = argv[i];
        }

        if(!is_valid_identifier(key))
        {
            ft_fprintf(2, "minishell: export: %s: not a valid identifier\n", key);
            exit_status = 1;
        }
        else
        {
            t_env *existing_var = env_get(shell_data->env_list, key);
            if (existing_var)
            {
                if(value)
                {
                    free(existing_var->value);
                    existing_var->value = xstrdup(value);
                }
                existing_var->exported = 1;
            }
            else
            {
                env_add_back(&shell_data->env_list, key, value);
            }
        }
        if(eq_ptr) *eq_ptr = '=';
        
        i++;
    }
    return (exit_status);
}
