/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:44:43 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 18:41:24 by helin            ###   ########.fr       */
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
 * @brief (修正版) 查找命令的完整路径
 *
 * 修正点:
 * 1. [BUG 1] 删除了 'PATH' 未设置时在 CWD 中搜索的
 * 非标准逻辑。
 * 2. [BUG 2] 正确处理了 'PATH' 中的空字符串 (::, :),
 * 将其视作 CWD ('.')。
 *
 * @param cmd The command to find (e.g., "ls", "./minishell").
 * @param env_list The environment list to find the PATH variable.
 * @return A newly allocated string containing a potential path, or NULL.
 */
char    *find_cmd_path(char *cmd, t_env *env_list)
{
    char    **paths;
    char    *full_path;
    t_env   *path_node;
    int     i;
    char    *dir_to_check; // [新] 用于处理 CWD

    if (!cmd || !*cmd)
        return (NULL);
    // 1. 如果是绝对/相对路径，直接返回副本
    if (ft_strchr(cmd, '/'))
        return (ft_strdup(cmd));

    // 2. 从环境变量中寻找 PATH
    path_node = env_get(env_list, "PATH");

    // 3. [修正 BUG 1] 如果 PATH 未设置 (unset),
    //    对于不含'/'的命令, 我们不搜索任何地方。
    if (!path_node)
        return (NULL);

    // 4. [正确] 如果 PATH 被设为空字符串 (e.g. export PATH=""),
    //    不搜索任何地方。
    if (!path_node->value || !*(path_node->value))
        return (NULL);

    // 5. PATH 存在且不为空，正常分割并搜索
    paths = ft_split(path_node->value, ':');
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
            break ; // Malloc 失败, 跳出循环

        // 7. [正确] 按照你的设计, 只检查文件是否存在 (F_OK)
        //    权限问题留给 validate_path()。
        if (access(full_path, F_OK) == 0)
        {
            free_split(paths);
            return (full_path); // 找到了！
        }
        free(full_path); // 没找到, 释放路径, 继续循环
    }

    // 8. 清理并返回
    free_split(paths);
    return (NULL); // 循环完毕, 未找到
}
