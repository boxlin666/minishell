/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globbing_match.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/29 22:53:37 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <dirent.h>

void	handle_backlash_star(char **pattern, char **string)
{
	(*pattern) += 2;
	(*string)++;
}

void	handle_match_char(char **pattern, char **string)
{
	(*pattern)++;
	(*string)++;
}

void	handle_detect_star(char **pattern, char **string,
			char **star, char **match)
{
	(*star) = (*pattern);
	(*match) = (*string);
	(*pattern)++;
}

void	handle_star_not_null(char **pattern, char **string,
			char **star, char **match)
{
	(*pattern) = (*star) + 1;
	(*match)++;
	(*string) = (*match);
}

int	ft_fnmatch(char *pattern, char *string)
{
	char	*star;
	char	*match;

	star = NULL;
	match = NULL;
	while (*string)
	{
		if (*pattern == '\\'
			&& *(pattern + 1) == '*' && *string == '*')
			handle_backlash_star(&pattern, &string);
		if (*pattern == *string)
			handle_match_char(&pattern, &string);
		else if (*pattern == '*')
			handle_detect_star(&pattern, &string, &star, &match);
		else if (star)
			handle_star_not_null(&pattern, &string, &star, &match);
		else
			return (0);
	}
	while (*pattern == '*')
		pattern++;
	if (*pattern == '\0' && *string == '\0')
		return (1);
	return (0);
}
