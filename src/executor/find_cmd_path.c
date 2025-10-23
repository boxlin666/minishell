/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:44:43 by helin             #+#    #+#             */
/*   Updated: 2025/10/23 17:49:45 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"
#include "utils.h"
#include "xwarp.h"
#include <stdlib.h>
#include <unistd.h>

/*
** 定义一个在 PATH 未设置时使用的后备路径。
** 这是符合 POSIX 规范的。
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
 * 1. [新] 当 'PATH' 未设置时, 使用 DEFAULT_FALLBACK_PATH (模仿 bash)
 * 2. [旧] 正确处理了 'PATH' 中的空字符串 (::, :), 将其视作 CWD ('.')。
 */
char    *find_cmd_path(char *cmd, t_env *env_list)
{
    char    **paths;
    char    *full_path;
    t_env   *path_node;
    int     i;
    char    *dir_to_check;
    char    *path_value_to_split; // [新] 用于指向要被分割的字符串

    if (!cmd || !*cmd)
        return (NULL);
    if (ft_strchr(cmd, '/'))
        return (ft_strdup(cmd));

    // 2. 从环境变量中寻找 PATH
    path_node = env_get(env_list, "PATH");

    // 3. [新] 决定使用哪个 PATH 字符串
    if (!path_node)
    {
        // PATH 被 unset, 使用我们的后备路径
        path_value_to_split = DEFAULT_FALLBACK_PATH;
    }
    else if (!path_node->value || !*(path_node->value))
    {
        // PATH 被设为空字符串 (e.g. export PATH=""), 不搜索。
        return (NULL);
    }
    else
    {
        // PATH 存在且不为空，正常使用
        path_value_to_split = path_node->value;
    }

    // 5. 使用选定的 path_value_to_split 进行分割
    paths = ft_split(path_value_to_split, ':');
    if (!paths)
        return (NULL); // Malloc 失败

    i = -1;
    full_path = NULL;
    while (paths[++i])
    {
        // 6. [修正 BUG 2] 检查空字符串, 它代表 CWD
        if (*(paths[i]) == '\0')
            dir_to_check = ".";
        else
            dir_to_check = paths[i];

        full_path = join_path(dir_to_check, cmd);
        if (!full_path)
            break ; // Malloc 失败

        if (access(full_path, F_OK) == 0)
        {
            free_split(paths);
            return (full_path); // 找到了！
        }
        free(full_path); // 没找到
    }

    free_split(paths);
    return (NULL); // 未找到
}
