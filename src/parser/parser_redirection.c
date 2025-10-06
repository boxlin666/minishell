/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_redirection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/06 18:21:51 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "minishell.h"
#include "xwarp.h"

bool    is_redirection(t_token_type type)
{
    return (type == REDIR_IN || type == REDIR_OUT || type == REDIR_APPEND || type == HEREDOC);
}

t_redir_type    convert_token_type_to_redir_type(t_token_type type)
{
    if (type == REDIR_IN)
        return (REDIR_INPUT);
    else if (type == REDIR_OUT)
        return (REDIR_OUTPUT);
    else if (type == REDIR_APPEND)
        return (_REDIR_APPEND);
    else if (type == HEREDOC)
        return (REDIR_HEREDOC);
    return (REDIR_NONE);
}

int is_ambiguous_redirect(t_list *token)
{
    t_token *token_struct;
    t_list  *seg_list;
    t_segment   *seg_struct;

    if (!token)
        return (0);
    token_struct = (t_token *)token->content;
    if (token_struct->type != WORD)
        return (0);
    seg_list = (t_list *)token_struct->segments;
    seg_struct = (t_segment *)seg_list->content;
    if (ft_lstsize(seg_list) == 1 && seg_struct->seg_type == VAR_EXPANSION && ft_strlen(token_struct->result) == 0)
        return (1);
    return (0);
}

void    print_ambiguous_redirect(t_list *token)
{ 
    t_token *token_struct;
    t_list  *seg_list;
    t_segment   *seg_struct;

    token_struct = (t_token *)token->content;
    seg_list = (t_list *)token_struct->segments;
    seg_struct = (t_segment *)seg_list->content;
    ft_fprintf(2, "minishell: %s ambiguous redirect\n", seg_struct->content);
}
