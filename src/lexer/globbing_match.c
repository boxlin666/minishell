/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globbing_match.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/28 21:01:01 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <dirent.h>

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
		{
			pattern += 2;
			string++;
		}
		if (*pattern == *string)
		{
			pattern++;
			string++;
		}
		else if (*pattern == '*')
		{
			star = pattern;
			match = string;
			pattern++;
		}
		else if (star)
		{
			pattern = star + 1;
			match++;
			string = match;
		}
		else
			return (0);
	}
	while (*pattern == '*')
		pattern++;
	if (*pattern == '\0' && *string == '\0')
		return (1);
	return (0);
}
