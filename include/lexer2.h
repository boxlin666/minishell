/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 16:16:48 by helin             #+#    #+#             */
/*   Updated: 2025/09/05 19:48:21 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

#include <stdbool.h>

/**
 * @enum e_token_type
 * @brief the token type of lexer
 */

typedef enum e_token_type
{
	TOKEN_WORD,         /**< command, parametre or filename */
	TOKEN_PIPE,         /**< pipe | */
	TOKEN_REDIR_IN,     /**< the redirection of input < */
	TOKEN_REDIR_OUT,    /**< the redirection of output > */
	TOKEN_REDIR_APPEND, /**< the append of output >> */
	TOKEN_HEREDOC,      /**< heredoc << */
	TOKEN_EOF           /**< end_of_file */
}	t_token_type;

/**
 * @struct s_token
 * @brief token unit to save the content and type of token
 */
typedef struct s_token
{
	char			*value;   /**< the string value of token */
	t_token_type	type;     /**< the type of token */
	bool			quoted;   /**< covered by quote or not */
	struct s_token	*next;    /**< the pointer of next token */
}	t_token;

#endif