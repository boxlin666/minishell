/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 14:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/11/06 21:11:42 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "minishell.h"
#include <linux/limits.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * @brief  get current working directory
 */
int	builtin_pwd(t_shell_data *shell_data)
{
	printf("%s\n", shell_data->current_pwd);
	return (0);
}
