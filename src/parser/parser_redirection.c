/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_redirection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/23 23:19:43 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "lexer.h"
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
    t_token *next_token_struct;
    t_list  *seg_list;
    t_segment   *seg_struct;

    if (!token)
        return (0);
    token_struct = (t_token *)token->content;
    if (token_struct->type != WORD)
        return (0);
    next_token_struct = (t_token *)(token->next)->content;
    if (token_struct->globbing_new_token == false)
        return (0);
    if (token_struct->globbing_new_token == true && next_token_struct->globbing_new_token == true)
        return (1);
    if (!token_struct->segments)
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
    if (!seg_list)
    {
        ft_fprintf(2, "minishell: %s ambiguous redirect\n", token_struct->before_wildcard);
        return;
    }
    seg_struct = (t_segment *)seg_list->content;
    ft_fprintf(2, "minishell: %s ambiguous redirect\n", seg_struct->content);
}

/**
 * @brief      通过解析重定向相关的 token 来创建一个 t_redir 结构体。
 * @param      tokens  指向当前 token 链表的指针。
 * @return     一个指向新分配的 t_redir 结构体的指针，失败则返回 NULL。
 * @note       此函数现在会处理模糊重定向的错误情况。
 */
t_redir *create_redir(t_list **tokens)
{
    t_redir     *redir;
    t_token_type redir_token_type;
    char        *filename;

    redir = ft_calloc(1, sizeof(t_redir));
    if (!redir)
        return (NULL);
    redir_token_type = peek_token_type(*tokens);
    redir->type = convert_token_type_to_redir_type(redir_token_type);
    redir->heredoc_fd  = -1;
    if (redir_token_type == HEREDOC)
        redir->to_expand = heredoc_body_to_expand(*tokens);
    else
        redir->to_expand = false;
    consume_token(tokens); // 消费重定向符号 ('>', '>>', '<', '<<')

    // 检查下一个 token 是否为 WORD
    if (peek_token_type(*tokens) != WORD)
    {
        free(redir);
        // 这里应该触发一个通用的语法错误
        return (NULL);
    }

    // --- 关键集成点 ---
    // 在我们接受这个 WORD 作为文件名之前，检查它是否是模糊重定向
    if (is_ambiguous_redirect(*tokens))
    {
        print_ambiguous_redirect(*tokens); // 打印特定的错误信息
        free(redir);
        // 通过返回 NULL 来通知上层调用者解析失败
        // 你可能还需要一个全局变量来设置 shell 的退出状态码
        // g_exit_code = 1;
        return (NULL);
    }
    // --- 集成结束 ---

    // 复制文件名/分隔符字符串
    filename = ft_strdup(((t_token *)(*tokens)->content)->content);
    if (!filename)
    {
        free(redir);
        return (NULL);
    }
    redir->filename = filename;
    consume_token(tokens); // 消费文件名/分隔符 token
    return (redir);
}

/**
 * @brief      Parses a redirection and adds it to an AST node's redirection list.
 * @param      tokens A pointer to the current token list.
 * @param      node   The AST node to which the redirection will be added.
 * @return     True on success, false on failure (malloc error or syntax error).
 */
bool add_redir_to_ast_node(t_list **tokens, t_ast_node *node)
{
    t_redir *redir_content;
    t_list  *new_list_node;

    // Use the helper function to parse tokens and create the redir struct.
    redir_content = create_redir(tokens);
    if (!redir_content)
    {
        // This indicates a syntax or malloc error.
        return (false);
    }

    // Create a new list node to hold the redir struct.
    new_list_node = ft_lstnew(redir_content);
    if (!new_list_node)
    {
        // If list node creation fails, we must clean up the redir struct.
        // Your parser_cleanup.c file should have this function.
        delete_redirection(redir_content);
        return (false);
    }

    // Add the new node to the back of the AST node's redirections list.
    ft_lstadd_back(&(node->redirs), new_list_node);
    return (true);
}
