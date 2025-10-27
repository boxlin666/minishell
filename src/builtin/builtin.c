/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:03:33 by helin             #+#    #+#             */
/*   Updated: 2025/10/26 22:16:57 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"

int is_builtin(const char *cmd) 
{ 
    if (!cmd) 
        return (0); 
    if (!ft_strcmp(cmd, "echo") || !ft_strcmp(cmd, "cd") 
        || (!ft_strcmp(cmd, "pwd")) || (!ft_strcmp(cmd, "export")) 
        || (!ft_strcmp(cmd, "unset")) || (!ft_strcmp(cmd, "env")) 
        || (!ft_strcmp(cmd, "exit"))) 
        return (1); 
    return (0); 
} 
 
int exec_builtin(t_ast_node *root, char **argv, t_exec_ctx *ctx , int original_fds[2])
{
    if (!argv || !argv[0]) 
        return (1); 
    if (!ft_strcmp(argv[0], "echo")) 
        return (builtin_echo(root, argv, ctx));
    else if (!ft_strcmp(argv[0], "cd")) 
        return (builtin_cd(argv, ctx->shell_data)); 
    else if (!ft_strcmp(argv[0], "pwd"))
        return (builtin_pwd(root, argv, ctx->shell_data));
    else if (!ft_strcmp(argv[0], "export")) 
        return (builtin_export(argv, ctx->shell_data)); 
    else if (!ft_strcmp(argv[0], "unset"))
        return (builtin_unset(argv, ctx->shell_data));
    else if (!ft_strcmp(argv[0], "env"))
        return (builtin_env(root, argv, ctx->shell_data));
    else if (!ft_strcmp(argv[0], "exit"))
        return (builtin_exit(root, argv, ctx, original_fds));
    return (1); 
}
