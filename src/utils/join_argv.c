/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join_argv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:54:51 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 21:59:45 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

char	*join_argv(int argc, char **argv)
{
	char	*result;
	char	*temp;
	int		i;

	if (argc <= 2)
		return (ft_strdup(""));
	result = ft_strdup(argv[2]);
	if (!result)
		return (NULL);
	i = 3;
	while (i < argc)
	{
		temp = result;
		result = ft_strjoin(result, " ");
		free(temp);
		if (!result)
			return (NULL);
		temp = result;
		result = ft_strjoin(result, argv[i]);
		free(temp);
		if (!result)
			return (NULL);
		i++;
	}
	return (result);
}
