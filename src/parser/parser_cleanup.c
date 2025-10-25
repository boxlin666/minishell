/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_cleanup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/25 20:32:56 by yanzhao          ###   ########.fr       */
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
		free(cur->content);
        free(cur);
        cur = tmp;
	}
	*lst = NULL;
}

/**
 * [修改后]
 * 释放一个 t_simple_cmd 节点。
 * 它只负责释放 argv 数组及其中的字符串。
 */
void	free_simple_cmd(t_simple_cmd *cmd_node)
{
	int	i;

	// [!! 增加检查 !!] 增加一个 NULL 检查更安全
	if (!cmd_node)
		return;

	i = 0;
	// 检查 cmd_node->argv 是否为 NULL
	// (例如命令是: > out, 此时没有 argv)
	while (cmd_node->argv && cmd_node->argv[i])
	{
		free(cmd_node->argv[i]);
		i++;
	}

	// 释放指针数组本身 (即使为 NULL，free(NULL) 也是安全的)
	free(cmd_node->argv);

	// [!! 关键修改 !!]
	// 移除了 ft_lstclear(&cmd_node->redirs, delete_redirection);
	// 因为 redirs 列表已经上移到 t_ast_node。

	// 释放 t_simple_cmd 结构体本身
	free(cmd_node);
}

/**
 * [修改后]
 * 递归地释放整个抽象语法树 (AST)。
 * 这个函数现在负责清理 t_ast_node 上的 redirs 列表，
 * 并正确处理所有 union 中的节点类型。
 */
void	free_ast(t_ast_node *root)
{
	if (!root)
		return;

	// [!! 关键修改 1 !!]
	// 释放此节点拥有的重定向列表。
	// 这必须在释放子节点 *之前* 或 *之后* (但在 free(root) 之前) 完成。
	ft_lstclear(&root->redirs, delete_redirection);

	// [!! 关键修改 2 !!]
	// 必须正确处理 union 中的每一种类型
	if (root->type == NODE_CMD)
	{
		// NODE_CMD: 释放它指向的 simple_cmd 节点
		free_simple_cmd(root->data.cmd_node);
	}
	else if (root->type == NODE_GROUP)
	{
		// NODE_GROUP: 递归释放括号内的子树
		free_ast(root->data.group_node);
	}
	else if (root->type == NODE_PIPE || root->type == NODE_AND
		|| root->type == NODE_OR)
	{
		// 二元操作符: 递归释放左右子树
		free_ast(root->data.binary_op.left);
		free_ast(root->data.binary_op.right);
	}
	// else if (root->type == NODE_NONE)
	// {
	//     // 无数据，什么也不做
	// }

	// 最后，释放 t_ast_node 结构体本身
	free(root);
}
