/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_segment.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 19:46:12 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/16 17:30:16 by yanzhao          ###   ########.fr       */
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
int	handle_var_normal(char *dst, char *var_name, int *index_dst, t_shell_data *shell_data)
{
	char	*tmp_var_name;
	char	*var_content;
	char	empty_str[1];
	t_env	*env_list;

	tmp_var_name = var_name + 1;
	env_list = env_get(shell_data->env_list, tmp_var_name);
	empty_str[0] = '\0';
	if (!env_list)
		var_content = empty_str;
	else
		var_content = env_list->value;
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
		t_expander_index *index, t_shell_data *shell_data)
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
	else
		handle_var_normal(dst, var_name, &index->dst, shell_data);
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
char    *expander(char *src, int exit_code, t_shell_data *shell_data)
{
    char                *dst;
    int                 len_dst;
    t_expander_index    index;
    char                next_char; // 用于预判的变量

    len_dst = ft_strlen_expand(src, exit_code, shell_data);
    if (len_dst == -1)
        return (NULL);
    dst = malloc(len_dst + 1);
    if (!dst)
        return (NULL);
    index.src = 0;
    index.dst = 0;
    while (src[index.src])
    {
        // 核心修改点在这里
        if (src[index.src] == '$')
        {
            // 向后看一个字符，进行预判
            next_char = src[index.src + 1];
            // 如果'$'是字符串的最后一个字符，或者其后的字符不是合法的变量字符
            // (字母数字、下划线)也不是特殊变量'?'，那么就把它当作普通字符处理。
            // 这就正确处理了 "$ "、"$/"、"$=" 等情况。
			if (ft_isdigit(next_char) || next_char == '$' || next_char == '!' || next_char == '#' || next_char == '*' || next_char == '@' || next_char == '-') 
				index.src += 2;
            else if (next_char == '\0' || (!ft_isalnum(next_char) && next_char != '_' && next_char != '?'))
			{
                // 只把 '$' 本身复制过去，然后继续处理下一个字符
                ft_memcpy(&dst[index.dst++], &src[index.src++], 1);
            }	
            else
            {
                // 确认是一个需要展开的变量后，才调用辅助函数
                if (!expander_helper(src, dst, exit_code, &index, shell_data))
                    return (free(dst), NULL);
            }
        }
        else
            ft_memcpy(&dst[index.dst++], &src[index.src++], 1);
    }
    dst[index.dst] = '\0';
    return (dst);
}
