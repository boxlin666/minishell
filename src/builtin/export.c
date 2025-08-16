/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:23:41 by helin             #+#    #+#             */
/*   Updated: 2025/08/16 15:43:19 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "stdio.h"
#include "xwarp.h"

/**
 * @brief  Check a string whether it is a valid identifier  
 *
 * @param  : The string to check
 * @return Returns 1 if valid, otherwise 0.
 */
static int is_valid_identifier(char *key)
{
    if(!key || *key == '\0' || ((!ft_isalpha(*key) && *key != '_')))
        return 0;
    key++;
    while(*key)
    {
        if(!ft_isalnum(*key) && *key != '_')
            return 0;
        key++;
    }
    return 1;
}

int	builtin_export(char **argv, t_env **env_list)
{
    int i = 1;
    int exit_status = 0;

    if(argv[i] == NULL)
    {
        env_print_sorted(*env_list);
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
            perror("unvalid identifier");
            exit_status = 1;
        }
        else
        {
            t_env *existing_var = env_get(*env_list, key);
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
                env_add_back(env_list, key, value);
            }
        }
        if(eq_ptr) *eq_ptr = '=';
        
        i++;
    }
    return (exit_status);
}
