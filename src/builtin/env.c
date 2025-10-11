/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 17:56:31 by helin             #+#    #+#             */
/*   Updated: 2025/10/11 17:24:49 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "stdio.h"

int	builtin_env(char **argv, t_shell_data *shell_data)
{
	t_env	*cur;

	// STEP 1: The critical argument check remains the same.
	// This is required by the subject, regardless of which print function is used.
	if (argv[1] != NULL)
	{
		// Use fprintf to print to the standard error stream (stderr).
		fprintf(stderr, "minishell: env: No options or arguments allowed\n");
		// Return a failure status code.
		return (1);
	}

	// STEP 2: Iterate through the environment list.
	cur = shell_data->env_list;
	while (cur)
	{
		// Only proceed if the key is valid.
		if (cur->key)
		{
			// This logic correctly handles the case where `value` might be NULL.
			// Passing a NULL pointer to `%s` in printf is undefined behavior,
			// so we must handle it explicitly.
			if (cur->value)
				printf("%s=%s\n", cur->key, cur->value);
			else
				printf("%s=\n", cur->key);
		}
		cur = cur->next;
	}

	// STEP 3: Return success status code.
	return (0);
}
