/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xwarp.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 12:57:34 by helin             #+#    #+#             */
/*   Updated: 2025/08/09 14:54:07 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef XWARP_H
# define XWARP_H

# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

void	*xmalloc(size_t size);
char	*xstrdup(const char *s);
int		xopen(const char *pathname, int flags, mode_t mode);
pid_t	xfork(void);
void	xpipe(int pipefd[2]);

int		xclose(int fd);
int		xdup(int oldfd);
int		xdup2(int oldfd, int newfd);
void	xfree(void *ptr);

char	*xgetcwd(char *buf, size_t size);
int		xchdir(const char *path);
int		xexecve(const char *path, char *const argv[], char *const envp[]);
int		xaccess(const char *pathname, int mode);
#endif