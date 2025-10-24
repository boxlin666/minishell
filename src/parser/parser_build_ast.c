/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_build_ast.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/24 15:40:36 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "minishell.h"
#include "xwarp.h"

/**
 * @brief Check if the start token is valid before pipeline
 * or the start token is valid after pipeline
 */
bool	is_command_boundary_ok(t_list *tokens)
{
	t_token_type	token_type;

	token_type = peek_token_type(tokens);
	if (token_type == PIPE || token_type == AND_OP
		|| token_type == OR_OP || token_type == RPAREN
		|| token_type == TOKEN_EOF)
		return (false);
	return (true);
}

/**
 * @brief 解析最高优先级的单元：一个被括号分组的命令或一个简单命令。
 * @param tokens 指向 token 链表当前位置的指针。
 * @return 代表解析单元的 AST 节点。
 */
t_ast_node  *parse_unit(t_list **tokens)
{
    t_ast_node  *sub_ast;    // 括号内命令解析出的子树
    t_ast_node  *group_node; // 包裹子树的、代表分组的父节点

    if (peek_token_type(*tokens) == LPAREN)
    {
        consume_token(tokens); // 消费掉 '('
        if (!is_command_boundary_ok(*tokens))
            return (parser_error(*tokens)); // 语法检查，如 "()" 或 "(|...)"

        sub_ast = parse_and_or(tokens); // 递归地解析括号内的所有内容
        if (!sub_ast)
            return (NULL); // 如果内部解析失败，直接返回

        if (peek_token_type(*tokens) != RPAREN)
        {
            free_ast(sub_ast); // 如果没有找到匹配的 ')'，释放已创建的子树并报错
            return (parser_error(*tokens));
        }
        consume_token(tokens); // 消费掉 ')'

        // --- 关键改动 1: 创建一个 NODE_GROUP 节点来包裹子树 ---
        group_node = create_group_node(sub_ast);
        if (!group_node)
        {
            free_ast(sub_ast); // 如果节点创建失败，清理并返回 NULL
            return (NULL);
        }

        // --- 关键改动 2: 在 ')' 之后，继续解析可能存在的重定向 ---
        // 这里的逻辑和你解析简单命令的重定向部分应该是一样的。
        // 你可能需要一个类似 add_redir_to_node 的函数来避免代码重复。
        while (is_redirection(peek_token_type(*tokens)))
        {
            // 此处调用一个函数来处理重定向，并将其添加到 group_node->redirs 列表中。
            // 这个函数的实现会和你 parse_simple_command 中的重定向处理逻辑类似。
            // 如果添加重定向失败，需要释放所有已分配的资源。
            //
            // 假设你有一个函数 int add_redir_to_cmd(t_list **tokens, t_simple_cmd *cmd, ...);
            // 你可能需要一个更通用的版本: int add_redir_to_ast_node(t_list **tokens, t_ast_node *node);
            // 这里为了演示，我们假设存在这样一个函数并返回 bool 值。
            //if (add_redir_to_ast_node(tokens, group_node) == false)
			if (!add_redir_to_node(tokens, group_node))
			{
                 free_ast(group_node);
                 return (parser_error(*tokens));
            }
        }
        return (group_node); // 返回包裹后的 group_node，而不是 sub_ast
    }
    else
        return (parse_simple_command(tokens));
}
/**
 * @brief Parses a pipeline (a series of commands connected by '|').
 * Pipe has a higher precedence than AND/OR.
 * @param tokens A pointer to the current position in the token list.
 * @return An AST node representing the entire pipeline.
 * @note 1st check if the start token is valid before pipeline.
 * 2nd after finishing parsing for the left node,
 * we parse the right side of the pipeline in the loop.
 * 3rd assemble the left node and right node, left node becomes root.
 */
t_ast_node	*parse_pipeline(t_list **tokens)
{
	t_ast_node	*left_node;
	t_ast_node	*right_node;

	if (!is_command_boundary_ok(*tokens))
		return (parser_error(*tokens));
	left_node = parse_unit(tokens);
	if (!left_node)
		return (NULL);
	while (peek_token_type(*tokens) == PIPE)
	{
		consume_token(tokens);
		if (!is_command_boundary_ok(*tokens))
			return (free_ast(left_node), parser_error(*tokens));
		right_node = parse_unit(tokens);
		if (!right_node)
		{
			free_ast(left_node);
			return (NULL);
		}
		left_node = create_binary_op_node(NODE_PIPE, left_node, right_node);
	}
	return (left_node);
}

/**
 * @brief Parses AND (&&) and OR (||) operators.
 * This is the entry point for parsing, as these have the lowest precedence.
 * @param tokens A pointer to the current position in the token list.
 * @return The root of the fully constructed AST.
 * @note: 1st parse the leftmost pipeline
 * 2nd after encountering "||" "&&" parse the right side
 * 3rd assemble the left node and right node, left node becomes root.
 */
t_ast_node	*parse_and_or(t_list **tokens)
{
	t_ast_node	*left_node;
	t_ast_node	*right_node;
	t_node_type	cur_ast_type;

	left_node = parse_pipeline(tokens);
	if (!left_node)
		return (NULL);
	while (peek_token_type(*tokens) == AND_OP
		|| peek_token_type(*tokens) == OR_OP)
	{
		if (peek_token_type(*tokens) == AND_OP)
			cur_ast_type = NODE_AND;
		else
			cur_ast_type = NODE_OR;
		consume_token(tokens);
		right_node = parse_pipeline(tokens);
		if (!right_node)
			return (free_ast(left_node), NULL);
		left_node = create_binary_op_node(cur_ast_type, left_node, right_node);
	}
	return (left_node);
}

/**
 * @brief The main entry point to build the AST from a token list.
 * @param tokens The head of the linked list of tokens.
 * @return The root node of the generated AST. Returns NULL on failure.
 * @note a command line should NOT start with TOKEN_EOF
 * after parsing, we should only have one token node (TOKEN EOF),
 * if not, there is a syntax error (ex: "echo hello)" "(echo hello) ls" )
 */
t_ast_node	*build_ast(t_list *tokens)
{
	t_list		*current;
	t_ast_node	*root;

	current = tokens;
	if (!current || peek_token_type(current) == TOKEN_EOF)
		return (NULL);
	root = parse_and_or(&current);
	if (!root)
		return (NULL);
	if (peek_token_type(current) != TOKEN_EOF)
	{
		free_ast(root);
		return (parser_error(current));
	}
	return (root);
}
