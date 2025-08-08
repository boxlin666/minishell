/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 09:54:40 by helin             #+#    #+#             */
/*   Updated: 2025/08/08 16:42:20 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "libft.h"

void ft_free_split(char **str)
{
    int i;

    if (!str)
        return;
    i = 0;
    while (str[i])
    {
        free(str[i]);
        i++;
    }
    free(str);
}

char *ft_strjoin3(char *s1, char *s2, char *s3)
{
    char *tmp = ft_strjoin(s1, s2);
    char *res = ft_strjoin(tmp, s3);
    return res;
}
