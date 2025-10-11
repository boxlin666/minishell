/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_globbing_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/10 20:53:25 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <dirent.h>

void	sort_result(char **result)
{
	int	i;
	int	j;
	int	k;
	char	*tmp;

	i = 0;
	while (result[i])
		i++;
	if (i <= 1)	
		return ;
	j = 0;
	while (j < i - 1)	
	{
		k = 0;
		while (result[k] && result[k + 1])
		{
			if (ft_strcmp(result[k], result[k + 1]) > 0)
			{
				tmp = result[k];
				result[k] = result[k + 1];
				result[k + 1] = tmp;
			}
			k++;	
		}
		j++;
	}
}

void	free_result(char **result)
{
	int	i;

	i = 0;
	while (result[i])
	{
		free(result[i]);
		i++;
	}
	free(result);
}

void	free_partial_result(char **result, int filled)
{
	int	j;

	if (!result)
		return ;
	j = 0;
	while (j < filled)
	{
		free(result[j]);
		j++;
	}
	free(result);
}
