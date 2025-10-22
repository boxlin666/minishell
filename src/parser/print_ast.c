/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:27:22 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 14:10:40 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h" // Assumed to contain all necessary struct definitions
#include <stdio.h>

/*
 * [辅助函数 - 无需修改]
 * 打印指定深度的缩进。
 */
static void	print_indent(int depth)
{
	int	i;

	i = 0;
	while (i < depth)
	{
		// 使用 "  " (两个空格) 作为一级缩进
		printf("  ");
		i++;
	}
}

/*
 * [辅助函数 - 无需修改]
 * 获取节点类型的字符串表示。
 */
static const char	*get_node_type_str(t_node_type type)
{
	if (type == NODE_CMD)
		return ("CMD");
	if (type == NODE_PIPE)
		return ("PIPE");
	if (type == NODE_AND)
		return ("AND (&&)");
	if (type == NODE_OR)
		return ("OR (||)");
	if (type == NODE_GROUP)
		return ("GROUP ()");
	return ("INVALID");
}

/*
 * [辅助函数 - 假设已存在且正确]
 * (这个函数你已经提供了，我们假设 REDIR_APPEND 是正确的 enum)
 * 获取重定向类型的字符串表示。
 */
static const char	*get_redir_type_str(t_redir_type type)
{
	if (type == REDIR_INPUT)
		return ("<");
	if (type == REDIR_OUTPUT)
		return (">");
	if (type == _REDIR_APPEND) // 假设你用的是 REDIR_APPEND
		return (">>");
	if (type == REDIR_HEREDOC)
		return ("<<");
	return ("?");
}

/**
 * [新辅助函数]
 * @brief 打印一个 AST 节点所关联的所有重定向。
 * @param node  需要打印重定向列表的 AST 节点。
 * @param depth 当前的缩进深度。
 */
static void	print_redirections(t_ast_node *node, int depth)
{
	t_list	*redir_node;
	t_redir	*redir;

	// [!! 关键修改 !!] 从 t_ast_node 而非 t_simple_cmd 获取 redirs
	redir_node = node->redirs;
	while (redir_node)
	{
		redir = (t_redir *)redir_node->content;
		print_indent(depth); // 使用传入的深度 (通常是 depth + 1)

		// [!! 关键修改 !!] 移除了 heredoc_fd 的打印
		printf("REDIR: %s \"%s\" (expand: %s)\n",
			get_redir_type_str(redir->type),
			redir->filename,
			redir->to_expand ? "true" : "false");
		redir_node = redir_node->next;
	}
}

/**
 * [修改后]
 * @brief 仅打印简单命令的 argv 数组。
 * @param cmd 包含 argv 的 t_simple_cmd 节点。
 */
static void	print_simple_cmd(t_simple_cmd *cmd)
{
	int	i;

	if (!cmd)
		return;

	// 打印 argv 数组
	printf(" [");
	i = 0;
	if (cmd->argv)
	{
		while (cmd->argv[i])
		{
			printf("\"%s\"", cmd->argv[i]);
			if (cmd->argv[i + 1])
				printf(", ");
			i++;
		}
	}
	printf("]\n");

	// [!! 关键修改 !!]
	// 移除了整个 "redir_node = cmd->redirs;" 循环。
	// 该逻辑已上移到 print_redirections 函数中。
}

/**
 * [修改后]
 * @brief 递归打印 AST，正确处理所有节点类型和重定向。
 */
static void	print_ast_recursive(t_ast_node *node, int depth)
{
	if (!node)
		return;

	// 1. 打印当前节点的类型和缩进
	print_indent(depth);
	printf("NODE: %s", get_node_type_str(node->type));

	// 2. [!! 关键修改 !!] 根据 union 类型分别处理
	if (node->type == NODE_CMD)
	{
		// NODE_CMD: 打印 argv (它会自己换行)
		print_simple_cmd(node->data.cmd_node);
	}
	else if (node->type == NODE_GROUP)
	{
		// NODE_GROUP: 换行并递归打印子树
		printf("\n");
		print_ast_recursive(node->data.group_node, depth + 1);
	}
	else if (node->type == NODE_PIPE || node->type == NODE_AND
		|| node->type == NODE_OR)
	{
		// 二元操作符: 换行并递归打印左右子树
		printf("\n");
		print_ast_recursive(node->data.binary_op.left, depth + 1);
		print_ast_recursive(node->data.binary_op.right, depth + 1);
	}
	else
	{
		// 其他类型 (如 NODE_NONE)
		printf("\n");
	}

	// 3. [!! 关键修改 !!] 打印 *此节点* 关联的重定向
	//    (适用于 CMD, GROUP, 甚至 PIPE 节点)
	print_redirections(node, depth + 1);
}

/*
 * [入口函数 - 无需修改]
 * 打印 AST 的主函数。
 */
void	print_ast(t_ast_node *root)
{
	if (!root)
	{
		printf("AST is empty.\n");
		return;
	}
	printf("--- Abstract Syntax Tree ---\n");
	print_ast_recursive(root, 0);
	printf("----------------------------\n");
}
