/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_simple_cmd_utils.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/21 22:13:15 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "minishell.h"
#include "xwarp.h"

char **convert_list_to_argv(t_list *argv_list)
{
    char    **argv;
    t_list  *current;
    int     size;
    int     i;

    size = ft_lstsize(argv_list);
    argv = (char **)malloc(sizeof(char *) * (size + 1));
    if (!argv)
        return (NULL);
    current = argv_list;
    i = 0;
    while (i < size)
    {
        argv[i] = ft_strdup((char *)current->content);
        if (!argv[i])
        {
            while (i > 0)
                free(argv[--i]);
            free(argv);
            return (NULL);
        }
        current = current->next;
        i++;
    }
    argv[i] = NULL;
    return (argv);
}

bool    is_simple_cmd_start(t_list *tokens)
{
    t_token_type token_type;

    if (!tokens)
        return (false);
    token_type = peek_token_type(tokens);
    if (token_type != PIPE && token_type != AND_OP
        && token_type != OR_OP && token_type != LPAREN
        && token_type != RPAREN && token_type != TOKEN_EOF)
        return (true);
    return (false);
}

void    free_parsed_simple_cmd(t_simple_cmd *cmd, t_list *argv_list)
{
    int i;

    i = 0;
    ft_lstclear(&cmd->redirs, delete_redirection);
    free_list_nodes_only(&argv_list);
    if (cmd->argv)
    {
        while (cmd->argv[i])
        {
            free(cmd->argv[i]);
            i++;
        }
    }
    free(cmd->argv);
    free(cmd);
}

bool    heredoc_body_to_expand(t_list *tokens)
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
    if (ft_lstsize(seg_list) == 1 && seg_struct->seg_type == LITERAL)
        return (true);
    return (false);
}

t_ast_node *create_group_node(t_ast_node *sub_ast)
{
    t_ast_node  *group_node;

    // 分配内存
    group_node = ft_calloc(1, sizeof(t_ast_node));
    if (!group_node)
        return (NULL);

    // 初始化节点
    group_node->type = NODE_GROUP;
    group_node->redirs = NULL; // 初始化重定向列表为空
    group_node->data.group_node = sub_ast; // 将括号内的子树链接到新节点上
    return (group_node);
}
