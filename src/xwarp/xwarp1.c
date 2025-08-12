/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xwarp1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 17:31:47 by helin             #+#    #+#             */
/*   Updated: 2025/08/09 14:45:06 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "xwarp.h"

void	*xmalloc(size_t size)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
	{
		perror("malloc failed");
		exit(EXIT_FAILURE);
	}
	return (ptr);
}

char	*xstrdup(const char *s)
{
	char	*dup;

	if (!s)
	{
		perror("xstrdup: NULL argument\n");
		exit(EXIT_FAILURE);
	}
	dup = ft_strdup(s);
	if (!dup)
	{
		perror("strdup failed");
		exit(EXIT_FAILURE);
	}
	return (dup);
}

int	xopen(const char *pathname, int flags, mode_t mode)
{
	int	fd;

	fd = open(pathname, flags, mode);
	if (fd == -1)
	{
		perror("open failed");
		exit(EXIT_FAILURE);
	}
	return (fd);
}

pid_t	xfork(void)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		perror("fork failed");
		exit(EXIT_FAILURE);
	}
	return (pid);
}

void	xpipe(int pipefd[2])
{
	if (pipe(pipefd) == -1)
	{
		perror("pipe failed");
		exit(EXIT_FAILURE);
	}
}
