/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_simple_cmd_utils.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/31 14:49:42 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

/**
 * @brief Frees a partially allocated argv array upon malloc failure.
 *
 * Iterates up to 'count' (the index that failed) freeing
 * each string, and then frees the main array pointer.
 *
 * @param argv   The array to free.
 * @param count  The number of elements (up to 'count') to free.
 * @return Always returns NULL (to be returned by the caller).
 */
static char	**free_argv_on_error(char **argv, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		free(argv[i]);
		i++;
	}
	free(argv);
	return (NULL);
}

/**
 * @brief Converts a t_list of strings into a NULL-terminated char array (argv).
 *
 * This function iterates through a t_list, duplicates each string
 * content, and stores the pointers in a new array. The array
 * is terminated by a NULL pointer.
 *
 * @param argv_list The list containing string contents.
 * @return A newly allocated argv array, or NULL on malloc failure.
 */
char	**convert_list_to_argv(t_list *argv_list)
{
	char	**argv;
	t_list	*current;
	int		size;
	int		i;

	size = ft_lstsize(argv_list);
	argv = (char **)malloc(sizeof(char *) * (size + 1));
	if (!argv)
		return (NULL);
	current = argv_list;
	i = 0;
	while (i < size)
	{
		argv[i] = ft_strdup(current->content);
		if (!argv[i])
			return (free_argv_on_error(argv, i));
		current = current->next;
		i++;
	}
	argv[i] = NULL;
	return (argv);
}

bool	is_simple_cmd_start(t_list *tokens)
{
	t_token_type	token_type;

	if (!tokens)
		return (false);
	token_type = peek_token_type(tokens);
	if (token_type != PIPE && token_type != AND_OP && token_type != OR_OP
		&& token_type != LPAREN && token_type != RPAREN
		&& token_type != TOKEN_EOF)
		return (true);
	return (false);
}

bool	heredoc_body_to_expand(t_list *tokens)
{
	t_token		*token_struct;
	t_list		*seg_list;
	t_segment	*seg_struct;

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

t_ast_node	*create_group_node(t_ast_node *sub_ast)
{
	t_ast_node	*group_node;

	group_node = ft_calloc(1, sizeof(t_ast_node));
	if (!group_node)
		return (NULL);
	group_node->type = NODE_GROUP;
	group_node->redirs = NULL;
	group_node->u_data.group_node = sub_ast;
	return (group_node);
}
