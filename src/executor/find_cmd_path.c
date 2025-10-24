/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:44:43 by helin             #+#    #+#             */
/*   Updated: 2025/10/24 21:08:29 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"
#include "utils.h"
#include "xwarp.h"
#include <stdlib.h>
#include <unistd.h>

/*
** (这个宏现在没有被使用了, 但保留它以供参考)
*/
#define DEFAULT_FALLBACK_PATH "/bin:/usr/bin"

/**
 * @brief (无需修改) Joins a directory path and a command name into a full path.
 */
static char *join_path(const char *dir, const char *cmd)
{
    char    *full_path;
    size_t  dir_len;
    size_t  cmd_len;

    dir_len = ft_strlen(dir);
    cmd_len = ft_strlen(cmd);
    full_path = (char *)malloc(sizeof(char) * (dir_len + 1 + cmd_len + 1));
    if (!full_path)
        return (NULL);
    ft_memcpy(full_path, dir, dir_len);
    full_path[dir_len] = '/';
    ft_memcpy(full_path + dir_len + 1, cmd, cmd_len);
    full_path[dir_len + 1 + cmd_len] = '\0';
    return (full_path);
}

/**
 * @brief (修正版) 查找命令的完整路径
 *
 * 修正点:
 * 1. [新] 当 'PATH' 未设置时, 只在当前工作目录 ('.') 查找。
 * 2. [旧] 正确处理了 'PATH' 中的空字符串 (::, :), 将其视作 CWD ('.')。
 */
char    *find_cmd_path(char *cmd, t_env *env_list)
{
    char    **paths;
    char    *full_path;
    t_env   *path_node;
    int     i;
    char    *dir_to_check;
    char    *path_value_to_split; // 用于指向要被分割的字符串

    if (!cmd || !*cmd)
        return (NULL);
    // If cmd has a '/', it's a direct path (e.g., "./minishell" or "/bin/ls")
    // We don't search PATH, just duplicate it.
    if (ft_strchr(cmd, '/'))
        return (ft_strdup(cmd));

    // 1. Get the PATH node from the environment list
    path_node = env_get(env_list, "PATH");

    // 2. [新逻辑] Handle the case where PATH is unset
    if (!path_node)
    {
        // PATH is unset. Per your request, we check *only* the current dir ('.')
        full_path = join_path(".", cmd);
        if (!full_path)
            return (NULL); // Malloc failed

        // Check if the file exists in the current directory
        if (access(full_path, F_OK) == 0)
            return (full_path); // Found it!

        // Not found in current directory
        free(full_path);
        return (NULL);
    }

    // 3. Handle the case where PATH is set to an empty string (e.g., export PATH="")
    if (!path_node->value || !*(path_node->value))
    {
        // PATH is "", search nowhere.
        return (NULL);
    }

    // 4. Handle the normal case: PATH has a value
    path_value_to_split = path_node->value;

    // 5. Split the PATH string by ':'
    paths = ft_split(path_value_to_split, ':');
    if (!paths)
        return (NULL); // Malloc failed

    // 6. Iterate through all directories in PATH
    i = -1;
    full_path = NULL;
    while (paths[++i])
    {
        // Handle empty strings in PATH (e.g., "::" or ":/bin" or "/bin:")
        // An empty string in PATH means "search current working directory (.')"
        if (*(paths[i]) == '\0')
            dir_to_check = ".";
        else
            dir_to_check = paths[i];

        full_path = join_path(dir_to_check, cmd);
        if (!full_path)
            break ; // Malloc failed in join_path

        // Use access(F_OK) to check if the file *exists*
        // We do *not* check for X_OK (execute permission) here.
        // Permission checks belong in the executor.
        if (access(full_path, F_OK) == 0)
        {
            free_split(paths);
            return (full_path); // Found the first match!
        }
        free(full_path); // Not found in this dir, try the next
    }

    // 7. Cleanup and return NULL
    free_split(paths);
    return (NULL); // Not found in any directory in PATH
}
