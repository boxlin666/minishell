/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 09:54:40 by helin             #+#    #+#             */
/*   Updated: 2025/10/31 18:41:07 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include "utils.h"
#include <limits.h>

void	free_split(char **str)
{
	int	i;

	if (!str)
		return ;
	i = 0;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}

char	*ft_strjoin3(char *s1, char *s2, char *s3)
{
	char	*tmp;
	char	*res;

	tmp = ft_strjoin(s1, s2);
	res = ft_strjoin(tmp, s3);
	free(tmp);
	return (res);
}

int	is_valid_identifier(char *key)
{
	if (!key || *key == '\0' || ((!ft_isalpha(*key) && *key != '_')))
		return (0);
	key++;
	while (*key)
	{
		if (!ft_isalnum(*key) && *key != '_')
			return (0);
		key++;
	}
	return (1);
}

static int	parse_digits_and_check_overflow(const char *arg, int sign,
		long *result)
{
	long	res_val;
	int		digit;

	res_val = 0;
	if (!*arg)
		return (0);
	while (*arg)
	{
		if (*arg < '0' || *arg > '9')
			return (0);
		digit = *arg - '0';
		if (sign == 1 && res_val > (LONG_MAX - digit) / 10)
			return (0);
		if (sign == -1 && -1 * res_val < (LONG_MIN + digit) / 10)
			return (0);
		res_val = res_val * 10 + digit;
		arg++;
	}
	*result = res_val * sign;
	return (1);
}

int	is_valid_exit_arg(const char *arg, long *value)
{
	int		sign;
	long	result;

	sign = 1;
	result = 0;
	if (!arg || !*arg)
		return (0);
	if (*arg == '-' || *arg == '+')
	{
		if (*arg == '-')
			sign = -1;
		arg++;
	}
	if (!parse_digits_and_check_overflow(arg, sign, &result))
		return (0);
	if (value)
		*value = result;
	return (1);
}
