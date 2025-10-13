/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:41:32 by helin             #+#    #+#             */
/*   Updated: 2025/10/13 11:11:05 by helin            ###   ########.fr       */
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
	NODE_GROUP,
}	t_node_type;

typedef struct s_ast_node
{
	t_node_type			type;
	t_list *redirs;
	union
	{
		t_simple_cmd	*cmd_node;
		struct s_ast_node *group_node;
		struct
		{
			struct s_ast_node	*left;
			struct s_ast_node	*right;
		}					binary_op;
	}					data;
} t_ast_node;

//parser.c
t_ast_node	*build_ast(t_list *tokens);
t_ast_node	*parse_and_or(t_list **tokens);
t_ast_node	*parse_pipeline(t_list **tokens);
t_ast_node	*parse_unit(t_list **tokens);
bool	is_command_boundary_ok(t_list *tokens);

//print_ast.c
void	print_ast(t_ast_node *root);

//parser_cleanup.c
void	delete_redirection(void *content);
void	free_list_nodes_only(t_list **lst);
void	free_simple_cmd(t_simple_cmd *cmd_node);
void	free_ast(t_ast_node *root);

//parser_ast_utils.c
t_ast_node	*create_binary_op_node(t_node_type type, t_ast_node *left, t_ast_node *right);
void	consume_token(t_list **tokens);
void	*parser_error(t_list *tokens);
t_token_type	peek_token_type(t_list *tokens);

//parser_redirection.c
bool    is_redirection(t_token_type type);
t_redir_type	convert_token_type_to_redir_type(t_token_type type);
int		is_ambiguous_redirect(t_list *token);
void	print_ambiguous_redirect(t_list *token);
t_redir *create_redir(t_list **tokens);
bool add_redir_to_ast_node(t_list **tokens, t_ast_node *node);

//parser_simple_cmd.c
int		create_tmp_argv_list(t_list **tokens, t_list **argv_list);
int		add_redir_to_cmd(t_list **tokens, t_simple_cmd *cmd, t_list *argv_list);
t_redir	*create_redir_struct(t_list **tokens, t_simple_cmd *cmd, t_list *argv_list, t_token_type redir_type);
t_ast_node	*parse_simple_command(t_list **tokens);
t_ast_node	*parse_simple_command_helper(t_list *argv_list, t_simple_cmd *cmd);

//parser_simple_cmd_utils.c
char	**convert_list_to_argv(t_list *argv_list);
bool	is_simple_cmd_start(t_list *tokens);
bool	heredoc_body_to_expand(t_list *tokens);
void	free_parsed_simple_cmd(t_simple_cmd *cmd, t_list *argv_list);
t_ast_node *create_group_node(t_ast_node *sub_ast);
#endif
