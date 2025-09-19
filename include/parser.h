/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:41:32 by helin             #+#    #+#             */
/*   Updated: 2025/09/19 20:36:20 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
#define PARSER_H

# include "lexer.h"
#include <stdbool.h>
# include <sys/types.h>

/**
 * @enum e_redir_type
 * @brief the type of redirection
 */
typedef enum e_redir_type
{
	REDIR_NONE,    /**< no redirection */
	REDIR_INPUT,   /**< input redirection < */
	REDIR_OUTPUT,  /**< output redirection > */
	REDIR_HEREDOC, /**< heredoc << */
	_REDIR_APPEND   /**< append redirection >> */
}	t_redir_type;

/**
 * @struct s_redir
 * @brief the node of redirection I/O 
 */
typedef struct s_redir
{
	char			*target;    /**< heredoc delimiter */
	t_redir_type	type;       /**< the type of redirection */
	int				heredoc_fd; /**< the pipe of heredoc */
	bool			to_expand;     /**< heredoc to expand variable or not */
	struct s_redir	*next;      /**< next redirection */
}	t_redir;

/**
 * @struct s_cmd
 * @brief command and its parametres, redirections
 */
typedef struct s_cmd
{
	char			**argv;       /**< argument array: {"ls","-l",NULL} */
	char			*path;        /**< path to execute (builtin 为 NULL) */
	pid_t			pid;          /**< the PID of child process */
	int				infile;       /**< input fd */
	int				outfile;      /**< output fd */
	int				setup_error;  /**< the error code of setting redirections */
	bool			is_builtin;   /**< is builtin command or not */

	t_redir			*redirs;      /**< the node list of redirection */
	struct s_cmd	*next;        /**< next command */
}	t_cmd;

/**
 * @struct s_ast
 * @brief the root node of AST
 */
typedef struct s_simple_cmd
{
	char **argv;
	t_redir *redirs;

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
void  print_ast(t_ast_node *root);


#endif