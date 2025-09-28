/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:13:50 by helin             #+#    #+#             */
/*   Updated: 2025/09/27 20:07:56 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include <unistd.h>
#include <stdio.h>
#include <linux/limits.h>
#include "xwarp.h"
#include "libft.h"

int	builtin_cd(char **argv, t_shell_data *shell_data)
{
    char old_pwd[PATH_MAX];
    char new_pwd[PATH_MAX];
    xgetcwd(old_pwd, sizeof(old_pwd));
    if(argv[1] == NULL)
    {
        t_env *home_env = env_get(shell_data->env_list, "HOME");
        if(home_env == NULL || home_env->value == NULL)
        {
            ft_fprintf(2, "cd: HOME not set\n");
            return 1;
        }
        xchdir(home_env->value);
    }
    else
        xchdir(argv[1]);
    if(argv[2])
    {
        ft_fprintf(2, "cd: too many arguments\n");
        return 1;
    }
    xgetcwd(new_pwd, sizeof(new_pwd));
    env_set(&shell_data->env_list, "OLDPWD", old_pwd);
    env_set(&shell_data->env_list, "PWD", new_pwd);
    return 0;
}
