/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:22:01 by helin             #+#    #+#             */
/*   Updated: 2025/08/17 21:00:23 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

int	builtin_exit(char **argv, t_env **env_list)
{
	long	exit_code;

	exit_code = 0;
	(void)env_list;
	if (argv[1])
	{
		if (argv[2])
		{
			ft_putstr_fd("minishell: exit: too many arguments\n", 2);
			return (1);
		}
		if (!is_valid_exit_arg(argv[1], &exit_code))
		{
			ft_putstr_fd("minishell: exit: ", 2);
			ft_putstr_fd(argv[1], 2);
			ft_putstr_fd(": numeric argument required", 2);
			exit(2);
		}
	}
	printf("exit\n");
	exit((unsigned char)exit_code);
	return (0);
}
