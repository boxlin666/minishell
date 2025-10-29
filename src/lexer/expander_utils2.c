/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 19:46:12 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/29 22:58:28 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "env.h"
#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/**
 * @brief detect if a string is ended with "$"
 * this is a helper function for function "assemble_segments"
 * in lexer_expander.c file
 */
int	dollar_ended_str(char *str)
{
	int	last_index;

	last_index = ft_strlen(str) - 1;
	if (last_index < 0)
		return (0);
	if (str[last_index] == '$')
		return (1);
	return (0);
}

/**
* @brief detect the special character for variable
*/
int	detect_special_var_c(char c)
{
	if (ft_isdigit(c) || c == '?' || c == '$' || c == '!'
		|| c == '#' || c == '*' || c == '@' || c == '-')
		return (1);
	return (0);
}
