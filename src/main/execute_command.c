/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 15:30:29 by helin             #+#    #+#             */
/*   Updated: 2025/11/03 14:46:53 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "minishell.h"

int	is_empty_cmd_line(t_list *head)
{
	t_token	*token_struct;

	token_struct = (t_token *)head->content;
	if (token_struct->type == TOKEN_EOF)
		return (1);
	return (0);
}

int	get_content_list(t_list *token_list, t_list **content_list,
		t_shell_data *shell_data)
{
	*content_list = expand_token_list(token_list, shell_data);
	if (!*content_list)
		return (2);
	*content_list = expand_globbing(*content_list);
	if (!*content_list)
	{
		ft_lstclear(content_list, delete_token);
		return (2);
	}
	*content_list = remove_empty_token(*content_list);
	return (0);
}

int	execute_command(char *line, t_shell_data *shell_data)
{
	t_list		*token_list;
	t_list		*content_list;
	t_ast_node	*ast_root;
	int			status;

	status = 0;
	token_list = refine_token_list(line);
	if (!token_list)
		return (2);
	if (get_content_list(token_list, &content_list, shell_data) != 0)
		return (ft_lstclear(&token_list, delete_token), 2);
	if (is_empty_cmd_line(content_list))
		return (ft_lstclear(&content_list, delete_token), 0);
	ast_root = build_ast(content_list);
	ft_lstclear(&content_list, delete_token);
	if (ast_root)
	{
		if (prepare_heredocs_ast(ast_root, ast_root, shell_data) != 0)
			return (free_ast(ast_root), 130);
	}
	else
		return (2);
	status = executor(ast_root, ast_root, shell_data);
	return (free_ast(ast_root), status);
}
