/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xwarp2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 14:17:40 by helin             #+#    #+#             */
/*   Updated: 2025/08/09 14:53:40 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "xwarp.h"

int	xclose(int fd)
{
	if (close(fd) == -1)
	{
		perror("close failed");
		exit(EXIT_FAILURE);
	}
	return (0);
}

int	xdup(int oldfd)
{
	int	newfd;

	newfd = dup(oldfd);
	if (newfd == -1)
	{
		perror("dup failed");
		exit(EXIT_FAILURE);
	}
	return (newfd);
}

int	xdup2(int oldfd, int newfd)
{
	if (dup2(oldfd, newfd) == -1)
	{
		perror("dup2 failed");
		exit(EXIT_FAILURE);
	}
	return (newfd);
}

void	xfree(void *ptr)
{
	if (ptr != NULL)
	{
		free(ptr);
		ptr = NULL;
	}
}
