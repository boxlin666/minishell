/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_simple_cmd.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/31 14:49:36 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

/*
 * @brief Duplicates a token's content and appends it as a new
 * node to the argv_list.
 *
 * @param tokens    A pointer to the token list.
 * @param argv_list A pointer to the temporary argv list to append to.
 * @return 1 on success, or 0 on failure (e.g., malloc failure).
 */
int	create_tmp_argv_list(t_list **tokens, t_list **argv_list)
{
	char	*content;
	t_list	*new_argv;
	char	*content_copy;

	if (!tokens || !*tokens)
		return (0);
	content = ((t_token *)(*tokens)->content)->result;
	content_copy = ft_strdup(content);
	if (!content_copy)
		return (0);
	new_argv = ft_lstnew(content_copy);
	if (!new_argv)
	{
		free(content_copy);
		return (0);
	}
	ft_lstadd_back(argv_list, new_argv);
	consume_token(tokens);
	return (1);
}

/*
 * @brief Processes the token loop for a simple command.
 *
 * Iterates while tokens are part of a simple command (WORD or REDIR).
 * It populates the argv_list with words and adds redirections to the node.
 *
 * @param tokens     A pointer to the current position in the token list.
 * @param node       The AST node (type NODE_CMD) to add redirections to.
 * @param argv_list  A pointer to the list of arguments being built.
 * @return 1 on success, 0 on failure (malloc error).
 */
static int	parse_simple_cmd_loop(t_list **tokens, t_ast_node *node,
		t_list **argv_list)
{
	while (is_simple_cmd_start(*tokens))
	{
		if (peek_token_type(*tokens) == WORD)
		{
			if (!create_tmp_argv_list(tokens, argv_list))
				return (0);
		}
		else if (is_redirection(peek_token_type(*tokens)))
		{
			if (add_redir_to_node(tokens, node) == -1)
				return (0);
		}
	}
	return (1);
}

/*
 * @brief Finalizes the simple command node after parsing.
 *
 * This function checks if any tokens (argv or redirs) were parsed.
 * If so, it converts the temporary argv_list into a char** array (cmd->argv).
 * It handles all necessary cleanup in case of errors.
 *
 * @param node       The AST node being built.
 * @param argv_list  The temporary list of arguments.
 * @return The completed t_ast_node on success, or NULL on failure/syntax error.
 */
static t_ast_node	*finalize_simple_cmd(t_ast_node *node, t_list *argv_list)
{
	t_simple_cmd	*cmd;

	cmd = node->u_data.cmd_node;
	if (!argv_list && !node->redirs)
		return (free_ast(node), NULL);
	if (argv_list)
	{
		cmd->argv = convert_list_to_argv(argv_list);
		free_list_nodes_only(&argv_list);
		if (!cmd->argv)
			return (free_ast(node), NULL);
	}
	return (node);
}

/*
 * @brief Parses a simple command (containing words and redirections).
 *
 * Allocates the primary AST node (NODE_CMD) and its corresponding
 * t_simple_cmd data structure. It then delegates to helpers to
 * process tokens and finalize the node.
 *
 * @param tokens A pointer to the current position in the token list.
 * @return A t_ast_node of type NODE_CMD on success, or NULL on failure.
 */
t_ast_node	*parse_simple_command(t_list **tokens)
{
	t_ast_node		*node;
	t_simple_cmd	*cmd;
	t_list			*argv_list;

	node = ft_calloc(1, sizeof(t_ast_node));
	if (!node)
		return (NULL);
	cmd = ft_calloc(1, sizeof(t_simple_cmd));
	if (!cmd)
		return (free(node), NULL);
	node->type = NODE_CMD;
	node->u_data.cmd_node = cmd;
	argv_list = NULL;
	if (!parse_simple_cmd_loop(tokens, node, &argv_list))
	{
		free_list_nodes_only(&argv_list);
		free_ast(node);
		return (NULL);
	}
	return (finalize_simple_cmd(node, argv_list));
}
