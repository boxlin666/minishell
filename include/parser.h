/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:41:32 by helin             #+#    #+#             */
/*   Updated: 2025/10/02 12:57:35 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
#define PARSER_H

# include "lexer.h"
#include <stdbool.h>
# include <sys/types.h>

/**
 * @enum e_redir_type
 * @brief Defines the type of I/O redirection.
 * This enum represents the static information parsed from the command line.
 */
typedef enum e_redir_type
{
	REDIR_NONE,    /**< Should not be used in a list, signifies no redirection. */
	REDIR_INPUT,   /**< Input redirection: < */
	REDIR_OUTPUT,  /**< Output redirection (truncate): > */
	REDIR_HEREDOC, /**< Here-document: << */
	_REDIR_APPEND   /**< Output redirection (append): >> */
}	t_redir_type;

/**
 * @struct s_redir
 * @brief  Represents a single I/O redirection.
 * This struct is intended to be stored as the `content` of a t_list node.
 */
typedef struct s_redir
{
	char			*filename;    /**< For <, >, >>: the file path.
	                               * For <<: the delimiter string. */
	t_redir_type	type;         /**< The type of redirection from e_redir_type. */
	int				heredoc_fd;   /**< EXECUTION-TIME data: The read-end fd of the
	                               * pipe used for the here-document. Is -1 until
	                               * the heredoc is processed by the executor. */
	bool			to_expand;    /**< For <<: true if the delimiter was not quoted,
	                               * meaning variables inside should be expanded. */
}	t_redir;

/**
 * @struct s_ast
 * @brief the root node of AST
 */
typedef struct s_simple_cmd
{
	char **argv;
	t_list *redirs;

	char *path;
	pid_t pid;
	int infile;
	int outfile;
	bool is_builtin;
}	t_simple_cmd;

typedef enum e_node_type
{
	NODE_NONE,
	NODE_CMD,
	NODE_PIPE,
	NODE_AND,
	NODE_OR,
}	t_node_type;

typedef struct s_ast_node
{
	t_node_type			type;
	union
	{
		t_simple_cmd	*cmd_node;
		struct
		{
			struct s_ast_node	*left;
			struct s_ast_node	*right;
		}					binary_op;
	}					data;
} t_ast_node;

//parser.c
t_ast_node	*build_ast(t_list *tokens);
void	print_ast(t_ast_node *root);
void	free_ast(t_ast_node *root);

#endif
