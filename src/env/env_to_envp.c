/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_to_envp.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 20:52:49 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 14:38:59 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"
#include "utils.h"

static int	populate_envp(char **envp, t_env *env_list)
{
	int	i;

	i = 0;
	while (env_list)
	{
		envp[i] = ft_strjoin3(env_list->key, "=", env_list->value);
		if (!envp[i])
		{
			while (i > 0)
			{
				i--;
				free(envp[i]);
			}
			free(envp);
			return (0);
		}
		i++;
		env_list = env_list->next;
	}
	envp[i] = NULL;
	return (1);
}

char	**env_to_envp(t_env *env_list)
{
	int		size;
	t_env	*tmp;
	char	**envp;

	size = 0;
	tmp = env_list;
	while (tmp)
	{
		size++;
		tmp = tmp->next;
	}
	envp = malloc(sizeof(char *) * (size + 1));
	if (!envp)
		return (NULL);
	if (!populate_envp(envp, env_list))
		return (NULL);
	return (envp);
}
