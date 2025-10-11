/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:25:12 by helin             #+#    #+#             */
/*   Updated: 2025/10/11 19:16:55 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "env.h"
#include "utils.h"
#include "libft.h"

int	builtin_unset(char **argv, t_shell_data *shell_data)
{
    if(!argv || !shell_data->env_list)
        return 1;
    int i = 1;
    while (argv[i])
    {
         if (argv[i][0] == '-' && argv[i][1] != '\0')
        {
            ft_fprintf(2, "minishell: export: -%c: invalid option\n", argv[i][1]);
            return (2); // Invalid options immediately return 2
        }
        env_remove_key(&shell_data->env_list, argv[i]);
        i++;
    }
    return 0;
}
