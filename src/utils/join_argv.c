/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join_argv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:54:51 by helin             #+#    #+#             */
/*   Updated: 2025/09/25 21:54:59 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

char	*join_argv(int argc, char **argv)
{
	char	*result;
	char	*temp;
	int		i;

	// Edge case: If there are no arguments to join (argc <= 2),
	// return an empty but allocated string to avoid NULL pointer issues.
	if (argc <= 2)
		return (ft_strdup(""));
	// Start by duplicating the first argument to be joined (argv[2]).
	// We use ft_strdup to ensure 'result' is on the heap and can be freed later.
	result = ft_strdup(argv[2]);
	if (!result)
		return (NULL); // Malloc failed
	// Loop through the rest of the arguments.
	i = 3;
	while (i < argc)
	{
		// --- Step 1: Join the current result with a space ---
		// Use a temporary pointer to hold the old 'result' address.
		temp = result;
		// 'ft_strjoin' allocates new memory for the combined string.
		result = ft_strjoin(result, " ");
		// Free the old 'result' memory to prevent leaks.
		free(temp);
		if (!result)
			return (NULL); // Malloc failed
		// --- Step 2: Join the new result (with space) with the next argument ---
		// Again, use the temp pointer to hold the current 'result' address.
		temp = result;
		// Join with the next argument from argv.
		result = ft_strjoin(result, argv[i]);
		// Free the intermediate result (the one that only had the space added).
		free(temp);
		if (!result)
			return (NULL); // Malloc failed
		i++;
	}
	// Return the final, fully concatenated string.
	return (result);
}
