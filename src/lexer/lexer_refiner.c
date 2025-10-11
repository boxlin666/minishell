/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_refiner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 23:43:45 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/10 22:18:53 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

/**
 * @brief (最终修正版) 处理 NORMAL 状态下的字符。
 * 以最简洁的方式，同时正确处理引号剥离和 $ 分割。
 */
int handle_seg_normal_mode(t_list **seg_head, t_refiner *refiner,
    t_state *state, char c)
{
    // 如果字符是一个“分割符”（引号或美元符号），它标志着前一个 segment 的结束。
    if (c == '\"' || c == '\'' || c == '$')
    {
        // 步骤 1: 将这个分割符之前的所有内容，作为一个 segment 保存下来。
        // (比如，如果缓冲区里有 "echo"，遇到 '$'，就把 "echo" 保存)
        if (!add_seg_node(seg_head, refiner, *state))
            return (0);

        // 步骤 2: 处理这个分割符本身
        if (c == '$')
        {
            // 如果是 '$'，它开启了一个新的 segment，所以把它放入（现在为空的）缓冲区。
            refiner->buffer[refiner->buffer_index++] = c;
        }
        else // 如果是引号...
        {
            // ...我们只改变状态，不把引号放入缓冲区。
            // 这就完美地保留了你队友原有的“引号剥离”逻辑。
            if (c == '\"')
                *state = IN_DOUBLE_QUOTE;
            else // c == '\''
                *state = IN_SINGLE_QUOTE;
        }
    }
    else // 如果字符是一个普通字符 (e.g., 'U', 'S', 'E', 'R', '?')
    {
        // 直接追加到当前缓冲区。
        // (如果缓冲区里已有'$'，它就会被追加成"$U", "$US", "$USE", "$USER", "$?")
        refiner->buffer[refiner->buffer_index++] = c;
    }
    return (1);
}

/**
 * @brief Handles a character when the refiner is in a quoted state.
 * If a matching closing quote is found, finalizes the quoted segment
 * and returns to the NORMAL state. Otherwise, appends the character.
 * @return 1 on success, 0 on failure.
 */
int	handle_seg_quoted_mode(t_list **seg_head, t_refiner *refiner,
	t_state *state, char c)
{
	if ((c == '\"' && *state == IN_DOUBLE_QUOTE)
		|| (c == '\'' && *state == IN_SINGLE_QUOTE))
	{
		if (!add_seg_node(seg_head, refiner, *state))
			return (0);
		*state = NORMAL;
	}
	else
	{
		refiner->buffer[refiner->buffer_index] = c;
		(refiner->buffer_index)++;
	}
	return (1);
}

/**
 * @brief Segments a token's string content into a list of semantic parts.
 * @param str The content string from a WORD token.
 * @return A pointer to the head of the segment list on success.
 * @return NULL on memory failure or if quotes are unclosed within the string.
 * @note Frees all allocated resources on failure.
 */
t_list	*create_segments(char *str)
{
	t_list		*seg_head;
	t_refiner	refiner;
	t_state		state;
	int			ret;

	seg_head = NULL;
	if (!init_refiner(&refiner, str))
		return (NULL);
	state = NORMAL;
	while (*str)
	{
		if (state == NORMAL)
			ret = handle_seg_normal_mode(&seg_head, &refiner, &state, *str);
		else if (state == IN_DOUBLE_QUOTE || state == IN_SINGLE_QUOTE)
			ret = handle_seg_quoted_mode(&seg_head, &refiner, &state, *str);
		if (!ret)
			return (ft_lstclear(&seg_head, delete_segment),
				free(refiner.buffer), NULL);
		str++;
	}
	if (!add_seg_node(&seg_head, &refiner, state))
		return (ft_lstclear(&seg_head, delete_segment),
			free(refiner.buffer), NULL);
	return (free(refiner.buffer), seg_head);
}
