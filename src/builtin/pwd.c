/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 14:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/28 17:41:45 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "xwarp.h"
#include "minishell.h"
#include <unistd.h>
#include <stdlib.h>

/**
 * @brief  get current working directory
 */
int     builtin_pwd(char **argv)
{
    char *current_dir;

    (void)argv;
    (void)shell_data;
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
