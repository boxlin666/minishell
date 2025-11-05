/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join_argv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:54:51 by helin             #+#    #+#             */
/*   Updated: 2025/11/05 20:29:20 by helin            ###   ########.fr       */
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
        // 1. Create the new joined string
        temp_result = ft_strjoin3(result, " ", argv[i]);

        // 2. Free the *old* string that result was pointing to.
        //    This is the crucial step to prevent the leak.
        free(result);

        // 3. Check if the new allocation failed
        if (!temp_result)
            return (NULL);

        // 4. Update result to point to the new, larger string
        result = temp_result;
        i++;
    }
	return (result);
}
