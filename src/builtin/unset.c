/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:25:12 by helin             #+#    #+#             */
/*   Updated: 2025/10/01 23:41:36 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "env.h"
#include "utils.h"

int	builtin_unset(char **argv, t_shell_data *shell_data)
{
    if(!argv || !shell_data->env_list)
        return 1;
    int i = 1;
    while (argv[i])
    {
        env_remove_key(&shell_data->env_list, argv[i]);
        i++;
    }
    return 0;
}
