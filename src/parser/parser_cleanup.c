/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_cleanup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/31 14:49:18 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

void	delete_redirection(void *content)
{
	t_redir	*redir;

	redir = (t_redir *)content;
	if (!redir)
		return ;
	if (redir->filename)
		free(redir->filename);
	free(redir);
}

void	free_list_nodes_only(t_list **lst)
{
	t_list	*cur;
	t_list	*tmp;

	if (!lst || !*lst)
		return ;
	cur = *lst;
	while (cur)
	{
		tmp = cur->next;
		free(cur->content);
		free(cur);
		cur = tmp;
	}
	*lst = NULL;
}

/*
 * @brief Frees a t_simple_cmd node.
 *
 * This function is responsible for freeing the argv array
 * and all the strings it contains.
 *
 * @param cmd_node The simple command node to free.
 */
void	free_simple_cmd(t_simple_cmd *cmd_node)
{
	int	i;

	if (!cmd_node)
		return ;
	i = 0;
	while (cmd_node->argv && cmd_node->argv[i])
	{
		free(cmd_node->argv[i]);
		i++;
	}
	free(cmd_node->argv);
	free(cmd_node);
}

/*
 * @brief Recursively frees the entire Abstract Syntax Tree (AST).
 *
 * This function clears the redirections list on the current node
 * and then recursively frees the appropriate child nodes based
 * on the node type in the union, before freeing the root node itself.
 *
 * @param root The root node of the AST (or sub-tree) to free.
 */
void	free_ast(t_ast_node *root)
{
	if (!root)
		return ;
	ft_lstclear(&root->redirs, delete_redirection);
	if (root->type == NODE_CMD)
	{
		free_simple_cmd(root->u_data.cmd_node);
	}
	else if (root->type == NODE_GROUP)
	{
		free_ast(root->u_data.group_node);
	}
	else if (root->type == NODE_PIPE || root->type == NODE_AND
		|| root->type == NODE_OR)
	{
		free_ast(root->u_data.s_binary_op.left);
		free_ast(root->u_data.s_binary_op.right);
	}
	free(root);
}
