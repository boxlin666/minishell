/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_print.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 13:19:03 by helin             #+#    #+#             */
/*   Updated: 2025/10/29 20:56:25 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"
#include "utils.h"
#include <stdio.h>

/*
 * 使用冒泡排序算法，根据 'key' 字段对 t_env 指针数组进行排序。
 */
static void	bubble_sort_env(t_env **arr, int n)
{
	int		swapped;
	int		i;
	t_env	*tmp;

	if (n < 2)
		return ;
	swapped = 1;
	while (swapped)
	{
		swapped = 0;
		i = 0;
		while (i < n - 1)
		{
			if (ft_strcmp(arr[i]->key, arr[i + 1]->key) > 0)
			{
				tmp = arr[i];
				arr[i] = arr[i + 1];
				arr[i + 1] = tmp;
				swapped = 1;
			}
			i++;
		}
		n--;
	}
}

static int	count_exported(t_env *env_list)
{
	int		count;
	t_env	*tmp;

	count = 0;
	tmp = env_list;
	while (tmp)
	{
		if (tmp->exported)
			count++;
		tmp = tmp->next;
	}
	return (count);
}

static void	fill_exported_array(t_env **arr, t_env *env_list)
{
	int		i;
	t_env	*tmp;

	i = 0;
	tmp = env_list;
	while (tmp)
	{
		if (tmp->exported)
		{
			arr[i] = tmp;
			i++;
		}
		tmp = tmp->next;
	}
}

static void	print_sorted_array(t_env **arr, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (ft_strcmp("_", arr[i]->key) != 0)
		{
			if (arr[i]->value)
				printf("declare -x %s=\"%s\"\n", arr[i]->key, arr[i]->value);
			else
				printf("declare -x %s\n", arr[i]->key);
		}
		i++;
	}
}

void	env_print_sorted(t_env *env_list)
{
	int		count;
	t_env	**arr;

	count = count_exported(env_list);
	if (count == 0)
		return ;
	arr = ft_calloc(count, sizeof(t_env *));
	if (!arr)
		return ;
	fill_exported_array(arr, env_list);
	bubble_sort_env(arr, count);
	print_sorted_array(arr, count);
	free(arr);
}
