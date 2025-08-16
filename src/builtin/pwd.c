/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 14:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/08/12 18:59:48 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "xwarp.h"
#include <unistd.h>
#include <stdlib.h>

/**
 * @brief  get current working directory
 */
int     builtin_pwd(char **argv, t_env **env_list)
{
    char *current_dir;

    (void)argv;
    (void)env_list;
    current_dir = xgetcwd(NULL, 0);
    if(current_dir == NULL)
    {
        perror("pwd: error retreving current directory:");
        return 1;
    }
    printf("%s\n", current_dir);
    free(current_dir);
    return 0;
}
