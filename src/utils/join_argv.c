/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join_argv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:54:51 by helin             #+#    #+#             */
/*   Updated: 2025/11/05 21:12:04 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "utils.h"
#include <stdlib.h>

char	*join_argv(int argc, char **argv)
{
	char	*result;
	char	*temp_result;
	int		i;

	if (argc <= 2)
		return (ft_strdup(""));
	result = ft_strdup(argv[2]);
	if (!result)
		return (NULL);
	i = 3;
	while (i < argc)
	{
		temp_result = ft_strjoin3(result, " ", argv[i]);
		free(result);
		if (!temp_result)
			return (NULL);
		result = temp_result;
		i++;
	}
	return (result);
}
