/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_expander.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 22:08:37 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/15 19:52:14 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"
#include "minishell.h"

/**
* @brief join s1 and s2 into one string,
* if all of them are NULL, return NULL.
* if only one of them is NULL,
* then copy paste the content of another one.
* this is a helper function for "assemble segments"
* to help append each expanded
* segment content into one string.
*/
char	*ft_strjoin_expand(char *s1, char *s2)
{
	size_t	len1;
	size_t	len2;
	char	*res;

	if (!s1 && !s2)
		return (NULL);
	if (s1 && !s2)
		return (ft_strdup(s1));
	if (!s1 && s2)
		return (ft_strdup(s2));
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	res = malloc(len1 + len2 + 1);
	if (!res)
		return (NULL);
	ft_memcpy(res, s1, len1);
	ft_memcpy(res + len1, s2, len2);
	res[len1 + len2] = '\0';
	return (res);
}

/**
* @brief expand the content inside the cur_seg_struct, if not necessary,
* then copy paste the original data.
* this is a helper function for "assemble_segments".
*/
char	*expand_variable(t_list *cur_seg_node, t_segment *cur_seg_struct,
			int exit_code, int prev_heredoc, t_shell_data *shell_data)
{
	char		*str_expand;

	if ((cur_seg_struct->seg_type == VAR_EXPANSION
			|| cur_seg_struct->seg_type == D_QUOTED_VAR) && !prev_heredoc)
	{
		if (!ft_strcmp(cur_seg_struct->content, "$")
			&& cur_seg_struct->seg_type == VAR_EXPANSION)
		{
			if (cur_seg_node->next)
				str_expand = ft_strdup("");
			else
				str_expand = ft_strdup("$");
		}
		else if (!ft_strcmp(cur_seg_struct->content, "$")
			&& cur_seg_struct->seg_type == D_QUOTED_VAR)
			str_expand = ft_strdup("$");
		else if (dollar_ended_str(cur_seg_struct->content)
			&& ft_strcmp("$$", cur_seg_struct->content))
			str_expand = ft_strdup(cur_seg_struct->content);
		else
			str_expand = expander(cur_seg_struct->content, exit_code, shell_data);
		return (str_expand);
	}
	return (ft_strdup(cur_seg_struct->content));
}

/**
* @brief assemble segments contents into str, if a segment is a variable,
* then expands it.
* this is a helper function for "get_cur_token_struct_result"
*/

/** @note if there is a str_expand ended by "$" and it is not the last node from
* segments linked list, then we need to trim the "$" at the end of the str_expand
*/

/** otherwise (if the str_expand ended by "$" and it is the last node
* from segments linked list), we need to keep the entier str_expand content and
* append it into str.
 */
/**
 * @brief (修改后) 将分段内容组装成字符串，如果分段是变量则展开。
 * expand_variable 函数应该足够智能，能处理所有展开的边界情况。
 */
char    *assemble_segments(t_list *cur_seg_node, int exit_code,
            int prev_heredoc, t_shell_data *shell_data)
{
    t_segment   *cur_seg_struct;
    char        *str_expand;
    char        *str;
    char        *tmp;

    str = NULL;
    while (cur_seg_node)
    {
        cur_seg_struct = (t_segment *)cur_seg_node->content;

        // 我们完全信任 expand_variable，它返回的结果应该是干净、完整且正确的。
        // 它不应该返回一个在中间过程需要被修正的、带有多余'$'的字符串。
        str_expand = expand_variable(cur_seg_node, cur_seg_struct,
                exit_code, prev_heredoc, shell_data);
		if (!str_expand)
            return (free(str), NULL);
		cur_seg_struct->str_expand = ft_strdup(str_expand);
		if (!cur_seg_struct->str_expand)
			return (free(str_expand), free(str), NULL);
		// ====================================================================
        // 核心修改：删除了下面这段补丁逻辑。
        // if (dollar_ended_str(str_expand)
        //     && cur_seg_node->next && ft_strcmp("$", str_expand))
        //     str_expand[ft_strlen(str_expand) - 1] = '\0';
        // ====================================================================

        tmp = ft_strjoin_expand(str, str_expand);
        if (!tmp)
            return (free(str_expand), free(str), NULL);
        free(str_expand);
        free(str);
        str = tmp;
        cur_seg_node = cur_seg_node->next;
    }
    return (str);
}

/*
* @brief Get the cur_token_struct->result value
* according to the informations from cur_token_struct
* this is a helper function for "expand_token_list"
*/
char	*get_cur_token_struct_result(t_token *cur_token_struct, int exit_code,
		int prev_heredoc, t_shell_data *shell_data)
{
	char	*token_result;

	if (cur_token_struct->segments)
	{
		token_result = assemble_segments(cur_token_struct->segments, exit_code,
				prev_heredoc, shell_data);
		if (!token_result)
			return (NULL);
	}
	else
		token_result = ft_strdup(cur_token_struct->content);
	return (token_result);
}

/**
 * @brief Assign the cur_token_struct->result for each
 token node inside token_list to finalize expansion process.
 */
t_list	*expand_token_list(t_list *token_list, int exit_code, t_shell_data *shell_data)
{
	t_list		*head_token_list;
	t_token		*cur_token_struct;
	int			prev_heredoc;

	head_token_list = token_list;
	if (check_for_illegal_token(token_list))
		return (ft_lstclear(&head_token_list, delete_token), NULL);
	prev_heredoc = 0;
	while (token_list)
	{
		cur_token_struct = (t_token *)token_list->content;
		if (!ft_strcmp(cur_token_struct->content, "$"))
			cur_token_struct->result = ft_strdup("$");
		else
			cur_token_struct->result = get_cur_token_struct_result
				(cur_token_struct, exit_code, prev_heredoc, shell_data);
		if (!cur_token_struct->result)
			return (ft_lstclear(&head_token_list, delete_token), NULL);
		token_list = token_list->next;
		if (cur_token_struct->type == HEREDOC)
			prev_heredoc = 1;
		else
			prev_heredoc = 0;
	}
	return (head_token_list);
}
