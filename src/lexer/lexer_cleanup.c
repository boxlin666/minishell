/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_cleanup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 17:51:33 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/15 22:27:16 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"

/**
 * @brief Frees a t_token struct and its internal content string.
 *
 * This function is designed to be used as a callback for ft_lstclear to
 * properly deallocate a token held in a linked list node.
 *
 * @param content A void pointer to the t_token to be freed.
 */
void	delete_token(void *content)
{
	t_token	*token;

	token = (t_token *)content;
	if (token->content)
		free(token->content);
	if (token->segments)
		ft_lstclear(&token->segments, delete_segment);
	if (token->result)
		free(token->result);
	if (token->wildcard)
		free(token->wildcard);
	if (token->before_wildcard)
		free(token->before_wildcard);
	free(token);
}

/**
 * @brief Prints an error message and frees all memory managed by the lexer.
 * @param lexer The lexer state to clean up.
 * @param err_msg The error message to print to stderr (file descriptor 2).
 * @note The lexer->buffer is set to NULL after being freed to prevent
 * double-freeing.
 */
void	clean_up_lexer(t_lexer *lexer, char *err_msg)
{
	ft_putstr_fd(err_msg, 2);
	if (lexer->buffer)
	{
		free(lexer->buffer);
		lexer->buffer = NULL;
	}
	if (lexer->head)
		ft_lstclear(&lexer->head, delete_token);
}
