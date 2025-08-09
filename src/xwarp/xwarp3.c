/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xwarp3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 14:42:17 by helin             #+#    #+#             */
/*   Updated: 2025/08/09 14:45:17 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "xwarp.h"

char	*xgetcwd(char *buf, size_t size)
{
	char	*ret;

	ret = getcwd(buf, size);
	if (ret == NULL)
	{
		perror("getcwd failed");
		exit(EXIT_FAILURE);
	}
	return (ret);
}

int	xchdir(const char *path)
{
	if (chdir(path) == -1)
	{
		perror("chdir failed");
		exit(EXIT_FAILURE);
	}
	return (0);
}

int	xexecve(const char *path, char *const argv[], char *const envp[])
{
	if (execve(path, argv, envp) == -1)
	{
		perror("execve failed");
		exit(127);
	}
	return (0);
}

int	xaccess(const char *pathname, int mode)
{
	if (access(pathname, mode) == -1)
	{
		perror("access failed");
		return (-1);
	}
	return (0);
}
