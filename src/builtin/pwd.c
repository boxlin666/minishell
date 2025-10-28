/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 14:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/10/25 22:24:13 by yanzhao          ###   ########.fr       */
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
int     builtin_pwd(t_ast_node *node, char **argv, t_shell_data *shell_data)
{
    char *current_dir;

    (void)argv;
    (void)shell_data;
    current_dir = xgetcwd(NULL, 0);
    if(current_dir == NULL)
    {
        perror("pwd: error retreving current directory:");
		free_ast(node);
		free_env_list(shell_data->env_list);
        return 1;
    }
    printf("%s\n", current_dir);
    free(current_dir);
	free_ast(node);
	free_env_list(shell_data->env_list);
    return 0;
}
