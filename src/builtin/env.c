/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 17:56:31 by helin             #+#    #+#             */
/*   Updated: 2025/08/16 15:07:49 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "stdio.h"

int	builtin_env(char **argv, t_env **env_list)
{
    t_env *cur;

    (void)argv;
    cur = *env_list;
    while (cur)
    {
        if (cur->value)
            printf("%s=%s\n", cur->key, cur->value);
        cur = cur->next;
    }
    return (0);
}
