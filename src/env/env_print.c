/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_print.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 13:19:03 by helin             #+#    #+#             */
/*   Updated: 2025/09/04 15:56:45 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env.h"
#include "libft.h"
#include "utils.h"
#include "xwarp.h"

/**
 * @brief  sort env variables
 *
 * @param  env node list: 
 * @param  n: numbers
 */
static void bubble_sort_env(t_env **arr, int n)
{
    int swapped=1;
    t_env *tmp;

    if (n < 2)
        return;
    while (swapped)
    {
        swapped = 0;
        for(int i = 0; i < n - 1 ; i++)
        {
            if (ft_strcmp(arr[i]->key, arr[i+1]->key) > 0)
            {
                tmp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = tmp;
                swapped = 1;
            }
        }
        n--;
    }       
}

void env_print_sorted(t_env *env_list)
{
    int count = 0;
    t_env *tmp = env_list;

    while (tmp)
    {
        if(tmp->exported)
            count++;
        tmp = tmp->next;
    }
    if(count == 0)
        return;
    t_env **arr = xmalloc(sizeof(t_env *) * count);
    if(!arr)
        return;
    tmp = env_list;
    for(int i = 0; tmp; tmp = tmp->next)
        if (tmp->exported)
            arr[i++] = tmp;
    
    bubble_sort_env(arr, count);

    for(int i = 0; i < count; i++)
    {
        if(ft_strcmp("_", arr[i]->key)==0)
            continue;
        if (arr[i]->value)
            printf("declare -x %s=\"%s\"\n", arr[i]->key, arr[i]->value);
        else
            printf("declare -x %s\n", arr[i]->key);
    }
    free(arr);
}