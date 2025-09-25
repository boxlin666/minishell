/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:13:50 by helin             #+#    #+#             */
/*   Updated: 2025/09/25 20:05:14 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include <unistd.h>
#include <stdio.h>
#include <linux/limits.h>
#include "xwarp.h"

int	builtin_cd(char **argv, t_env **env_list)
{
    char old_pwd[PATH_MAX];
    // char new_pwd[PATH_MAX];
    xgetcwd(old_pwd, sizeof(old_pwd));
    (void)env_list; // To avoid unused parameter warning for now
    (void)argv;
    return 0;
}