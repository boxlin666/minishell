/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:22:01 by helin             #+#    #+#             */
/*   Updated: 2025/08/17 21:24:47 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "libft.h"
#include "utils.h"
#include "signals.h"
#include <stdio.h>
#include <stdlib.h>

extern volatile sig_atomic_t g_exit_status;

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
            g_exit_status = 1;
			return (g_exit_status);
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
    g_exit_status = (unsigned char)exit_code;
    exit(g_exit_status);
	return (0);
}
