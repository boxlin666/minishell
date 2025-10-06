/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_cleanup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/06 17:39:24 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "minishell.h"
#include "xwarp.h"

void    delete_redirection(void *content)
{
    t_redir *redir;

    redir = (t_redir *)content;
    if (!redir)
        return;
    if (redir->filename)
        free(redir->filename);
    free(redir);
}

void	free_list_nodes_only(t_list **lst)
{
    t_list  *cur;
	t_list	*tmp;

	if (!lst || !*lst)
		return ;
    cur = *lst;
	while (cur)
	{
        tmp = cur->next;
        free(cur);
        cur = tmp;
	}
	*lst = NULL;
}

void    free_simple_cmd(t_simple_cmd *cmd_node)
{
    int i;

    i = 0; 
    while (cmd_node->argv && cmd_node->argv[i])
    {
        free(cmd_node->argv[i]);
        i++;
    }
    free(cmd_node->argv);
    ft_lstclear(&cmd_node->redirs, delete_redirection);
    free(cmd_node);
}

void    free_ast(t_ast_node *root)
{
    if (!root)
        return ;
    if (root->type == NODE_CMD)
    {
        free_simple_cmd(root->data.cmd_node);
    }
    else
    {
        free_ast(root->data.binary_op.left);
        free_ast(root->data.binary_op.right);
    }
    free(root);
}