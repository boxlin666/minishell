/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:44:43 by helin             #+#    #+#             */
/*   Updated: 2025/08/08 16:10:13 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "libft.h"
#include "executor.h"
#include "utils.h"

char *find_cmd_path(char *cmd, t_env *env_list)
{
    if (!cmd || ft_strchr(cmd, '/'))  
    {
        if (access(cmd, X_OK) == 0)
            return ft_strdup(cmd);
        return NULL;
    }

    char *path_value = env_get(env_list, "PATH")->value;
    if (!path_value)
        return NULL;

    char **dirs = ft_split(path_value, ':');
    if (!dirs)
        return NULL;

    char *full_path = NULL;
    for (int i = 0; dirs[i]; i++)
    {
        char *tmp = ft_strjoin(dirs[i], "/");
        full_path = ft_strjoin(tmp, cmd);

        if (access(full_path, X_OK) == 0)
            break;
        free(full_path);
        full_path = NULL;
    }

    //ft_free_split(dirs);
    return full_path;
}
