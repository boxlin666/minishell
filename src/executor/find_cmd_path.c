/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:44:43 by helin             #+#    #+#             */
/*   Updated: 2025/10/09 22:01:53 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"
#include "utils.h"
#include "xwarp.h"
#include <stdlib.h>
#include <unistd.h>

/**
 * @brief Joins a directory path and a command name into a full path.
 * A more efficient alternative to using two ft_strjoin calls.
 * Example: join_path("/bin", "ls") -> "/bin/ls"
 * @return A newly allocated string with the full path, or NULL on error.
 */
static char	*join_path(const char *dir, const char *cmd)
{
	char	*full_path;
	size_t	dir_len;
	size_t	cmd_len;

	dir_len = ft_strlen(dir);
	cmd_len = ft_strlen(cmd);
	// Allocate memory for "dir" + "/" + "cmd" + "\0"
	full_path = (char *)malloc(sizeof(char) * (dir_len + 1 + cmd_len + 1));
	if (!full_path)
		return (NULL);
	// Copy the directory path
	ft_memcpy(full_path, dir, dir_len);
	// Add the separator
	full_path[dir_len] = '/';
	// Copy the command name
	ft_memcpy(full_path + dir_len + 1, cmd, cmd_len);
	// Add the null terminator
	full_path[dir_len + 1 + cmd_len] = '\0';
	return (full_path);
}

/**
 * @brief Finds the full path for a given command.
 *
 * This function correctly separates the logic of finding a path from validating
 * its executability. It lets the executor (using execve) make the final
 * determination, allowing for proper error reporting like "Permission denied".
 *
 * @param cmd The command to find (e.g., "ls", "./minishell").
 * @param env_list The environment list to find the PATH variable.
 * @return A newly allocated string containing the valid path, or NULL if the
 * command is not found in PATH. If cmd is a path, it returns a copy
 * of it, letting the executor validate its existence.
 */
char	*find_cmd_path(char *cmd, t_env *env_list)
{
	char	**paths;
	char	*full_path;
	t_env	*path_node;
	int		i;

	// If cmd is empty or null, it can't be a command.
	if (!cmd || !*cmd)
		return (NULL);
	// 1. If cmd is an absolute or relative path (contains '/'), do not search PATH.
	// Return a copy of the command string directly. The executor will then
	// try to execute it and will produce the correct error if it doesn't exist
	// or isn't executable (e.g., "No such file or directory", "Permission denied").
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	// 2. Search for the command in the PATH environment variable.
	path_node = env_get(env_list, "PATH");
	if (!path_node || !path_node->value)
	{
        // Fallback: Check if the command exists in the current directory.
        // We still need to check if it's executable.
        if (access(cmd, X_OK) == 0)
        {
            // If we just return strdup(cmd), execve might not find it
            // because it doesn't automatically search CWD.
            // It's safer to build an explicit relative path like "./cmd".
            full_path = ft_strjoin("./", cmd);
            return (full_path);
        }
        return (NULL); // Not in CWD either, so command not found.
    }
	paths = ft_split(path_node->value, ':');
	if (!paths)
		return (NULL); // Malloc error in ft_split.
	i = 0;
	while (paths[i])
	{
		// Use an efficient helper to join path and command. No memory leaks.
		full_path = join_path(paths[i], cmd);
		if (!full_path) // Malloc error in join_path.
			break ;
		// Check for EXISTENCE (F_OK) only. Not executability (X_OK).
		// If it exists, we've found our candidate.
		if (access(full_path, F_OK) == 0)
		{
			free_split(paths);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	free_split(paths);
	return (NULL);
}
