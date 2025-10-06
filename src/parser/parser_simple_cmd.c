/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_simple_cmd.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/06 21:16:37 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "minishell.h"
#include "xwarp.h"

int     create_tmp_argv_list(t_list **tokens, t_list **argv_list)
{
    char    *content;
    t_list  *new_argv;

    if (!tokens || !*tokens)
        return (0);
    content = ((t_token *)(*tokens)->content)->result;
    new_argv = ft_lstnew(content);
    if (!new_argv)
        return (0);
    ft_lstadd_back(argv_list, new_argv);
    consume_token(tokens);
    return (1);
}

t_redir *create_redir_struct(t_list **tokens, t_simple_cmd *cmd, t_list *argv_list, t_token_type redir_type)
{
    t_redir *redir;

    redir = (t_redir *)malloc(sizeof(t_redir));
    if (!redir)
        return (free_parsed_simple_cmd(cmd, argv_list), NULL);
    redir->type = convert_token_type_to_redir_type(redir_type);
    redir->filename = ft_strdup(((t_token *)(*tokens)->content)->result);
    if (!redir->filename)
        return (free(redir), free_parsed_simple_cmd(cmd, argv_list), NULL);
    redir->heredoc_fd = -1;
    if (redir_type == HEREDOC)
        redir->to_expand = heredoc_body_to_expand(*tokens);
    else
        redir->to_expand = false;
    return (redir);
}

int add_redir_to_cmd(t_list **tokens, t_simple_cmd *cmd, t_list *argv_list)
{
    t_redir *redir;
    t_token_type    redir_type;

    redir_type = peek_token_type(*tokens);
    consume_token(tokens);
    if (!*tokens || peek_token_type(*tokens) != WORD || is_ambiguous_redirect(*tokens))
    {
        if (is_ambiguous_redirect(*tokens))
            return (print_ambiguous_redirect(*tokens), 0);
        return (parser_error(*tokens), 0);
    }
    redir = create_redir_struct(tokens, cmd, argv_list, redir_type);
    if (!redir)
        return (0);
    ft_lstadd_back(&cmd->redirs, ft_lstnew(redir));
    consume_token(tokens);
    return (1);
}

t_ast_node  *parse_simple_command_helper(t_list *argv_list, t_simple_cmd *cmd)
{
    t_ast_node  *node;

    if (!argv_list && !cmd->redirs)
        return (NULL);
    if (argv_list)
    {
        cmd->argv = convert_list_to_argv(argv_list);
        if (!cmd->argv)
            return (free_list_nodes_only(&argv_list),NULL);
        free_list_nodes_only(&argv_list);
    }
    node = (t_ast_node *)malloc(sizeof(t_ast_node));
    if (!node)
        return (NULL);
    node->type = NODE_CMD;
    node->data.cmd_node = cmd;
    return (node);
}

bool    start_with_empty_var(t_list *tokens)
{
    t_token *token_struct;
    t_list  *seg_list;
    t_segment   *seg_struct;

    if (!tokens)
        return (false);
    token_struct = (t_token *)tokens->content;
    if (token_struct->type != WORD)
        return (false);
    seg_list = (t_list *)token_struct->segments;
    seg_struct = (t_segment *)seg_list->content; 
    if (ft_lstsize(seg_list) == 1 && seg_struct->seg_type == VAR_EXPANSION && ft_strlen(token_struct->result) == 0)
        return (true);
    return (false);
}

t_ast_node *parse_simple_command(t_list **tokens)
{
    t_simple_cmd *cmd;
    t_ast_node   *node;
    t_list       *argv_list;

    cmd = (t_simple_cmd *)ft_calloc(1, sizeof(t_simple_cmd));
    if (!cmd)
        return (NULL);
    argv_list = NULL;
    if (start_with_empty_var(*tokens) == true)
        consume_token(tokens);
    while (is_simple_cmd_start(*tokens))
    {
        if (peek_token_type(*tokens) == WORD)
        {
           if (!create_tmp_argv_list(tokens, &argv_list))
                return (free_parsed_simple_cmd(cmd, argv_list), NULL);
        }
        else if (is_redirection(peek_token_type(*tokens)))
        {
            if (!add_redir_to_cmd(tokens, cmd, argv_list))
                return (free_parsed_simple_cmd(cmd, argv_list), NULL);
        }
    }
    node = parse_simple_command_helper(argv_list, cmd);
    if (!node)
        return (free_parsed_simple_cmd(cmd, argv_list), NULL);
    return (node);
}

