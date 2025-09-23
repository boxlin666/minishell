/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_segment.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 19:46:12 by yanzhao           #+#    #+#             */
/*   Updated: 2025/09/23 20:39:57 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
 * @brief handle the special variable "$?" (exit code variable)
 */
int	handle_var_exit_code(int exit_code, int *index_dst, char *dst)
{
	char	*exit_code_str;

	exit_code_str = ft_itoa(exit_code);
	if (!exit_code_str)
		return (0);
	ft_memcpy(&dst[*index_dst], exit_code_str, ft_strlen(exit_code_str));
	(*index_dst) += ft_strlen(exit_code_str);
	free(exit_code_str);
	return (1);
}

/**
* @brief handle the normale variable to expand such as $PATH, $USER, etc.
*/
int	handle_var_normal(char *dst, char *var_name, int *index_dst)
{
	char	*tmp_var_name;
	char	*var_content;

	tmp_var_name = var_name + 1;
	var_content = getenv(tmp_var_name);
	if (var_content)
	{
		ft_memcpy(&dst[*index_dst], var_content, ft_strlen(var_content));
		(*index_dst) += ft_strlen(var_content);
	}
	return (1);
}

/**
* @brief helper function for "expander" to fill out the dst (expansion result)
*/
int	expander_helper(char *src, char *dst, int exit_code,
		t_expander_index *index)
{
	char	*var_name;

	var_name = ft_substr(&src[index->src], 0, get_var_len(&src[index->src]));
	if (!var_name)
		return (0);
	if (!ft_strcmp(var_name, "$_"))
		return ((index->src) += ft_strlen(var_name), free(var_name), 1);
	else if (detect_special_var_str(var_name))
	{
		if (!ft_strcmp(var_name, "$?"))
		{
			if (!handle_var_exit_code(exit_code, &index->dst, dst))
				return (free(var_name), 0);
		}
	}
	else if (ft_strcmp(var_name, "$") == 0)
		dst[(index->dst)++] = '$';
	else
		handle_var_normal(dst, var_name, &index->dst);
	return (index->src += ft_strlen(var_name), free(var_name), 1);
}

/**
* @brief the main expand function to expand variable 
* from each segment node content (src)
* dst considered as result of expansion process.
* used for function "expand_token_list"
* @note ATTENTION: all the special variables such as
* "$0-9 $$ $! $# $* $@ $-" will not be expanded and
* will be transformed as empty string as expansion output
* EXCEPT $? will be expanded as exit code from last cmd line
*/
char	*expander(char *src, int exit_code)
{
	char				*dst;
	int					len_dst;
	t_expander_index	index;

	len_dst = ft_strlen_expand(src, exit_code);
	if (len_dst == -1)
		return (NULL);
	dst = malloc(len_dst + 1);
	if (!dst)
		return (NULL);
	index.src = 0;
	index.dst = 0;
	while (src[index.src])
	{
		if (src[index.src] == '$')
		{
			if (!expander_helper(src, dst, exit_code, &index))
				return (free(dst), NULL);
		}
		else
			ft_memcpy(&dst[index.dst++], &src[index.src++], 1);
	}
	dst[index.dst] = '\0';
	return (dst);
}
