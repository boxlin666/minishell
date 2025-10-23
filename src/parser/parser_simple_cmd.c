/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_simple_cmd.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/23 23:21:17 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "minishell.h"
#include "xwarp.h"

/**
 * [修改后]
 * 将 token 的内容复制一份，添加为 t_list 节点到 argv_list 的末尾。
 * * @param tokens    Token 列表的指针。
 * @param argv_list 临时 argv 列表的指针。
 * @return 1 (成功) 或 0 (失败, e.g., malloc 失败)。
 */
int create_tmp_argv_list(t_list **tokens, t_list **argv_list)
{
	char	*content;
	t_list	*new_argv;
	char	*content_copy;

	if (!tokens || !*tokens)
		return (0);
	content = ((t_token *)(*tokens)->content)->result;

	// [!! 关键修改 !!]
	// 我们必须复制 (strdup) token 的内容。
	// 原始的 token 列表在解析后可能会被释放，
	// 我们需要为 AST (最终的 argv) 创建一个独立的副本。
	content_copy = ft_strdup(content);
	if (!content_copy)
		return (0);

	// 使用复制后的内容创建新节点
	new_argv = ft_lstnew(content_copy);
	if (!new_argv)
	{
		free(content_copy); // 释放刚才 strdup 的内存
		return (0);
	}
	ft_lstadd_back(argv_list, new_argv);
	consume_token(tokens);
	return (1);
}

/**
 * [修改后]
 * 创建并填充一个新的 t_redir 结构体。
 * (注意：这个函数现在与 t_simple_cmd 和 argv_list 完全解耦)
 *
 * @param tokens        Token 列表的指针 (用于获取 filename)。
 * @param redir_type    重定向的类型 (e.g., HEREDOC, OUTPUT)。
 * @return 成功时返回 t_redir 指针，失败时返回 NULL。
 */
t_redir *create_redir_struct(t_list **tokens, t_token_type redir_type)
{
	t_redir *redir;
	
	redir = ft_calloc(1, sizeof(t_redir));
	if (!redir)
		return (NULL); // [!! 简化 !!] 失败时只返回 NULL，由调用者处理清理

	redir->type = convert_token_type_to_redir_type(redir_type);
	redir->filename = ft_strdup(((t_token *)(*tokens)->content)->result);
	if (!redir->filename)
		return (free(redir), NULL); // [!! 简化 !!] 清理自身

	// [!! 关键修改 !!]
	// 删除了 redir->heredoc_fd = -1; 这一行。
	// fd 是“执行时”数据，不应该出现在“解析时”的 AST 中。
	redir->heredoc_fd = -1;
	if (redir_type == HEREDOC)
		redir->to_expand = heredoc_body_to_expand(*tokens);
	else
		redir->to_expand = false;

	return (redir);
}

/**
 * [新函数] (替换 add_redir_to_cmd)
 * 解析一个重定向，并将其添加到 t_ast_node 的 redirs 列表中。
 *
 * @param tokens Token 列表的指针。
 * @param node   [!! 关键修改 !!] 目标 t_ast_node 节点。
 * @return 1 (成功) 或 0 (失败)。
 */
int	add_redir_to_node(t_list **tokens, t_ast_node *node)
{
	t_redir			*redir;
	t_token_type	redir_type;
	t_list			*new_redir_node;

	redir_type = peek_token_type(*tokens);
	consume_token(tokens); // 消耗重定向符号 (>, <, >>, <<)

	// 检查重定向目标是否有效
	if (!*tokens || peek_token_type(*tokens) != WORD || is_ambiguous_redirect(*tokens))
	{
		if (is_ambiguous_redirect(*tokens))
			return (print_ambiguous_redirect(*tokens), 0);
		return (parser_error(*tokens), 0);
	}

	// [!! 关键修改 !!] 调用已解耦的 create_redir_struct
	// 注意：不再需要传递 cmd 和 argv_list
	redir = create_redir_struct(tokens, redir_type);
	if (!redir)
		return (0); // Malloc 失败

	// [!! 关键修改 !!] 将重定向添加到 t_ast_node
	new_redir_node = ft_lstnew(redir);
	if (!new_redir_node)
		return (free(redir), 0); // Malloc 失败

	ft_lstadd_back(&node->redirs, new_redir_node);

	consume_token(tokens); // 消耗文件名
	return (1);
}


/**
 * [重构后] (合并了 parse_simple_command 和 parse_simple_command_helper)
 * 解析一个简单命令（包含单词和重定向）。
 *
 * @param tokens Token 列表的指针。
 * @return 成功时返回一个类型为 NODE_CMD 的 t_ast_node，失败时返回 NULL。
 */
t_ast_node	*parse_simple_command(t_list **tokens)
{
	t_ast_node		*node;
	t_simple_cmd	*cmd;
	t_list			*argv_list;

	// [!! 关键修改 !!] 我们首先创建 AST 节点和 CMD 节点
	node = ft_calloc(1, sizeof(t_ast_node));
	if (!node)
		return (NULL);
	cmd = ft_calloc(1, sizeof(t_simple_cmd));
	if (!cmd)
		return (free(node), NULL);

	// 立即将它们关联起来
	node->type = NODE_CMD;
	node->data.cmd_node = cmd;
	argv_list = NULL;
	// node->redirs 已经是 NULL (因为 calloc)

	// 循环处理所有属于这个简单命令的 token
	while (is_simple_cmd_start(*tokens))
	{
		if (peek_token_type(*tokens) == WORD)
		{
			// 调用修改后的 create_tmp_argv_list
			if (!create_tmp_argv_list(tokens, &argv_list))
				return (free_list_nodes_only(&argv_list), free_ast(node), NULL);
		}
		else if (is_redirection(peek_token_type(*tokens)))
		{
			// [!! 关键修改 !!] 调用新的 add_redir_to_node
			if (!add_redir_to_node(tokens, node))
				return (free_list_nodes_only(&argv_list), free_ast(node), NULL);
		}
	}

	// [!! 关键修改 !!] (原 helper 的逻辑)
	// 循环结束，处理收集到的 argv_list

	// 检查是否至少解析到了一个东西（一个参数或一个重定向）
	if (!argv_list && !node->redirs)
		return (free_ast(node), NULL); // 这是一个空的解析单元，是语法错误

	if (argv_list)
	{
		cmd->argv = convert_list_to_argv(argv_list);
		free_list_nodes_only(&argv_list); // 释放临时列表结构
		if (!cmd->argv)
			return (free_ast(node), NULL); // convert 内部 malloc 失败
	}
	// 如果 argv_list 为 NULL，cmd->argv 保持为 NULL (calloc 所赐)，这是正确的

	return (node); // 返回构造好的 AST 节点
}
