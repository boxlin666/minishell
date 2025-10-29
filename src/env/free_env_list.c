/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_env_list.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 22:06:00 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/29 20:58:29 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include <stdlib.h>

void	free_env_list(t_env *env_list)
{
	t_env	*next_env_list;

	if (!env_list)
		return ;
	while (env_list)
	{
		free(env_list->key);
		free(env_list->value);
		next_env_list = env_list->next;
		free(env_list);
		env_list = next_env_list;
	}
}
