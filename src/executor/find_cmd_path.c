/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:44:43 by helin             #+#    #+#             */
/*   Updated: 2025/10/11 17:52:46 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"
#include "utils.h"
#include "xwarp.h"
#include <stdlib.h>
#include <unistd.h>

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
 * @brief Finds the full path for a given command, separating find logic from
 * permission checks.
 *
 * @param cmd The command to find (e.g., "ls", "./minishell").
 * @param env_list The environment list to find the PATH variable.
 * @return A newly allocated string containing a potential path. The executor
 * is responsible for the final validation (e.g., checking execute permissions).
 * Returns NULL if the command is not found.
 */
char    *find_cmd_path(char *cmd, t_env *env_list)
{
    char    **paths;
    char    *full_path;
    t_env   *path_node;
    int     i;

    if (!cmd || !*cmd)
        return (NULL);
    // 1. 如果是绝对/相对路径，直接返回副本，让执行器处理。
    if (ft_strchr(cmd, '/'))
        return (ft_strdup(cmd));
    // 2. 从环境变量中寻找 PATH。
    path_node = env_get(env_list, "PATH");
    // 3. 如果 PATH 未设置 (unset), 则在当前目录(CWD)中查找。
    if (!path_node)
    {
        // *** 关键修正 ***
        // 只检查文件是否存在 (F_OK)，不检查执行权限 (X_OK)。
        // 这样才能把权限问题留给执行器去报告。
        if (access(cmd, F_OK) == 0)
        {
            // execve 需要一个包含'/'的路径才能在当前目录执行，
            // 所以我们返回 "./cmd" 而不是 "cmd"。
            return (ft_strjoin("./", cmd));
        }
        return (NULL); // 在当前目录也不存在，命令确实找不到。
    }
    // 如果 PATH 被设为空字符串 (e.g. export PATH=""), 则不搜索任何地方。
    if (!path_node->value || !*(path_node->value))
        return (NULL);
    // 4. PATH 存在且不为空，正常分割并搜索。
    paths = ft_split(path_node->value, ':');
    if (!paths)
        return (NULL);
    i = -1;
    while (paths[++i])
    {
        full_path = join_path(paths[i], cmd);
        if (!full_path)
            break ;
        // 在 PATH 路径中，同样只检查文件是否存在 (F_OK)。
        if (access(full_path, F_OK) == 0)
        {
            free_split(paths);
            return (full_path);
        }
        free(full_path);
    }
    free_split(paths);
    return (NULL);
}
