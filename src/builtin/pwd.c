/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 14:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/28 15:44:50 by yanzhao          ###   ########.fr       */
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
int     builtin_pwd(t_ast_node *node, char **argv, t_exec_ctx *ctx)
{
    char *current_dir;

    (void)argv;
    current_dir = xgetcwd(NULL, 0);
    if(current_dir == NULL)
    {
        perror("pwd: error retreving current directory:");
		free_ast(node);
		free_env_list(ctx->shell_data->env_list);
        return 1;
    }
    printf("%s\n", current_dir);
    free(current_dir);
	free_ast(node);
	free_env_list(ctx->shell_data->env_list);
    ft_lstclear(ctx->pid_list, NULL);
    return 0;
}
