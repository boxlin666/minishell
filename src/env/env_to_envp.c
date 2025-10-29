/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_to_envp.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 20:52:49 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 20:52:57 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"
#include "utils.h"

/*
 * 辅助函数：填充 envp 数组。
 * 遍历链表，为每个节点创建 "KEY=VALUE" 字符串。
 * 成功返回 1。如果 malloc 失败，它会清理已分配的所有内容
 * (包括 envp 本身) 并返回 0。
 */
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

/*
 * 主函数：将 t_env 链表转换为 envp (char **) 格式的数组。
 * 该数组以 NULL 结尾。
 */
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
