/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 09:54:40 by helin             #+#    #+#             */
/*   Updated: 2025/08/17 20:16:39 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include "utils.h"
#include "xwarp.h"
#include <limits.h>

void	ft_free_split(char **str)
{
	int	i;

	if (!str)
		return ;
	i = 0;
	while (str[i])
	{
		xfree(str[i]);
		i++;
	}
	xfree(str);
}

char	*ft_strjoin3(char *s1, char *s2, char *s3)
{
	char	*tmp;
	char	*res;

	tmp = ft_strjoin(s1, s2);
	res = ft_strjoin(tmp, s3);
	return (res);
}

/**
 * @brief  Check a string whether it is a valid identifier  
 *
 * @param  : The string to check
 * @return Returns 1 if valid, otherwise 0.
 */
int is_valid_identifier(char *key)
{
    if(!key || *key == '\0' || ((!ft_isalpha(*key) && *key != '_')))
        return 0;
    key++;
    while(*key)
    {
        if(!ft_isalnum(*key) && *key != '_')
            return 0;
        key++;
    }
    return 1;
}

int is_valid_exit_arg(const char *arg, long *value)
{
    int sign = 1;
    long result = 0;

    if (!arg || !*arg)
        return 0; 
    if (*arg == '-' || *arg == '+')
    {
        if (*arg == '-')
            sign = -1;
        arg++;
    }

    if (!*arg)
        return 0;

    while (*arg)
    {
        if (*arg < '0' || *arg > '9')
            return 0;

        int digit = *arg - '0';

        if (sign == 1 && result > (LONG_MAX - digit) / 10)
            return 0;
        if (sign == -1 && -result < (LONG_MIN + digit) / 10)
            return 0; 
        result = result * 10 + digit;
        arg++;
    }
    if (value)
        *value = result * sign;
    return 1;
}
