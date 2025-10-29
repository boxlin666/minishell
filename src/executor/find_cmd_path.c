/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:44:43 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 21:47:19 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"
#include "utils.h"
#include <stdlib.h>
#include <unistd.h>

static char	*join_path(const char *dir, const char *cmd)
{
	char	*full_path;
	size_t	dir_len;
	size_t	cmd_len;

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

static char	*check_current_dir(char *cmd)
{
	char	*full_path;

	full_path = join_path(".", cmd);
	if (!full_path)
		return (NULL);
	if (access(full_path, F_OK) == 0)
		return (full_path);
	free(full_path);
	return (NULL);
}

static char	*check_one_path(char *dir_str, char *cmd)
{
	char	*dir_to_check;
	char	*full_path;

	if (*dir_str == '\0')
		dir_to_check = ".";
	else
		dir_to_check = dir_str;
	full_path = join_path(dir_to_check, cmd);
	if (!full_path)
		return (NULL);
	if (access(full_path, F_OK) == 0)
		return (full_path);
	free(full_path);
	return (NULL);
}

static char	*search_path_list(char *path_value, char *cmd)
{
	char	**paths;
	char	*full_path;
	int		i;

	paths = ft_split(path_value, ':');
	if (!paths)
		return (NULL);
	i = -1;
	full_path = NULL;
	while (paths[++i])
	{
		full_path = check_one_path(paths[i], cmd);
		if (full_path)
			break ;
	}
	free_split(paths);
	return (full_path);
}

char	*find_cmd_path(char *cmd, t_env *env_list)
{
	t_env	*path_node;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	path_node = env_get(env_list, "PATH");
	if (!path_node)
		return (check_current_dir(cmd));
	if (!path_node->value || !*(path_node->value))
		return (NULL);
	return (search_path_list(path_node->value, cmd));
}
