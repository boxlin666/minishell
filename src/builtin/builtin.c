/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:03:33 by helin             #+#    #+#             */
/*   Updated: 2025/09/27 20:04:04 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"

static const t_builtin g_builtins[] = {
    {"echo",   builtin_echo},
    {"cd",     builtin_cd},
    {"pwd",    builtin_pwd},
    {"export", builtin_export},
    {"unset",  builtin_unset},
    {"env",    builtin_env},
    {"exit",   builtin_exit}
};

static const size_t g_builtin_count = sizeof(g_builtins) / sizeof(t_builtin);

int is_builtin(const char *cmd)
{
    size_t i;

    if (!cmd)
        return (0);
    for (i = 0; i < g_builtin_count; i++)
    {
        if (ft_strcmp(cmd, g_builtins[i].name) == 0)
            return (1);
    }
    return (0);
}

int exec_builtin(char **argv, t_shell_data *shell_data)
{
    size_t i;

    if (!argv || !argv[0])
        return (1);
    for (i = 0; i < g_builtin_count; i++)
    {
        if (ft_strcmp(argv[0], g_builtins[i].name) == 0)
            return (g_builtins[i].func(argv, shell_data));
    }
    return (1);
}
