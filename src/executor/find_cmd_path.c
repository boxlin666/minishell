/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:44:43 by helin             #+#    #+#             */
/*   Updated: 2025/09/20 19:04:22 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "libft.h"
#include "executor.h"
#include "utils.h"
#include "xwarp.h"

char *find_cmd_path(char *cmd, t_env *env_list)
{
    char    **paths;
    char    *path_var;
    char    *full_path;
    char    *temp_path;
    int     i;

    // If cmd is an absolute or relative path (contains '/'), check it directly.
    if (ft_strchr(cmd, '/'))
    {
        if (access(cmd, F_OK | X_OK) == 0)
            return (ft_strdup(cmd)); // Command is a valid path.
        return (NULL); // Path is invalid or not executable.
    }
    // Get the PATH environment variable.
    path_var = env_get(env_list, "PATH") ? env_get(env_list, "PATH")->value : NULL;
    if (!path_var)
        return (NULL); // PATH not set, cannot search.
    // Split the PATH variable into an array of directory strings.
    paths = ft_split(path_var, ':');
    if (!paths)
        return (NULL);
    i = 0;
    while (paths[i])
    {
        // Construct the full path: directory + "/" + command
        temp_path = ft_strjoin(paths[i], "/");
        full_path = ft_strjoin(temp_path, cmd);
        // Check if the constructed path exists and is executable.
        if (access(full_path, X_OK) == 0)
        {
            free_split(paths);
            return (full_path); // Found it.
        }
        free(full_path);
        i++;
    }
    free_split(paths);
    return (NULL); // Command not found in any PATH directory.
}

