/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:03:32 by helin             #+#    #+#             */
/*   Updated: 2025/11/03 14:08:37 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/**
 * @brief  Extracts a line (up to and including '\n', or to EOF)
 * from the stash.
 * Updates the stash to contain only the remainder.
 *
 * @param  stash_ptr  Pointer to the static stash string.
 * @return char* A new string (the line), or NULL on malloc error or EOF.
 */
static char	*extract_line(char **stash_ptr)
{
	char	*line;
	char	*new_stash;
	char	*newline_ptr;
	size_t	line_len;
	size_t	stash_len;

	if (!*stash_ptr || **stash_ptr == '\0')
		return (free(*stash_ptr), *stash_ptr = NULL, NULL);
	newline_ptr = ft_strchr(*stash_ptr, '\n');
	stash_len = ft_strlen(*stash_ptr);
	if (newline_ptr)
		line_len = (newline_ptr - *stash_ptr) + 1;
	else
		line_len = stash_len;
	line = ft_substr(*stash_ptr, 0, line_len);
	if (!line)
		return (NULL);
	new_stash = ft_substr(*stash_ptr, line_len, stash_len - line_len);
	if (!new_stash)
		return (free(line), NULL);
	free(*stash_ptr);
	*stash_ptr = new_stash;
	return (line);
}

/**
 * @brief  Reads from fd into the stash until a '\n' is found or EOF.
 *
 * @param  fd         File descriptor to read from.
 * @param  stash_ptr  Pointer to the static stash string.
 * @return int        0 on success, -1 on read error or malloc error.
 */
static int	read_to_stash(int fd, char **stash_ptr)
{
	ssize_t	bytes_read;
	char	*buf;
	char	*temp;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (-1);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buf), -1);
		if (bytes_read == 0)
			break ;
		buf[bytes_read] = '\0';
		temp = ft_strjoin(*stash_ptr, buf);
		free(*stash_ptr);
		*stash_ptr = temp;
		if (!*stash_ptr)
			return (free(buf), -1);
		if (ft_strchr(*stash_ptr, '\n'))
			break ;
	}
	return (free(buf), 0);
}

/**
 * @brief  Returns the next line from a file descriptor.
 *
 * @param  fd  File descriptor.
 * @return char* The line (heap-allocated), or NULL if EOF or error.
 */
char	*get_next_line(int fd)
{
	char		*line;
	int			result;
	static char	*stash[1024];

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	result = read_to_stash(fd, &stash[fd]);
	if (result == -1)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	line = extract_line(&stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
	}
	return (line);
}
