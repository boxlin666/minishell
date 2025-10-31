/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:41:32 by helin             #+#    #+#             */
/*   Updated: 2025/10/31 14:46:25 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "lexer.h"
# include <stdbool.h>
# include <sys/types.h>

/**
 * @enum e_redir_type
 * @brief Defines the type of I/O redirection.
 * This enum represents the static information parsed from the command line.
 */
typedef enum e_redir_type
{
	REDIR_NONE,
	REDIR_INPUT,
	REDIR_OUTPUT,
	REDIR_HEREDOC,
	_REDIR_APPEND
}								t_redir_type;

/**
 * @struct s_redir
 * @brief  Represents a single I/O redirection.
 * This struct is intended to be stored as the `content` of a t_list node.
 * filename: < For <, >, >>: the file path.
 * << for the delimite string.
 * to_expand: <<: true if the delimiter was not quoted
 */
typedef struct s_redir
{
	char						*filename;
	t_redir_type				type;
	bool						to_expand;
	int							heredoc_fd;
}								t_redir;

/**
 * @struct s_ast
 * @brief the root node of AST
 */
typedef struct s_simple_cmd
{
	char						**argv;
}								t_simple_cmd;

typedef struct s_exec_ctx
{
	int							in_fd;
	int							out_fd;
	t_env						*env_list;
	int							*last_status;
	t_list						**pid_list;
	bool						is_pipe;
	t_list						*open_fds;
	int							setup_pipe;
	t_shell_data				*shell_data;
}								t_exec_ctx;

typedef enum e_node_type
{
	NODE_NONE,
	NODE_CMD,
	NODE_PIPE,
	NODE_AND,
	NODE_OR,
	NODE_GROUP,
}								t_node_type;

typedef struct s_ast_node
{
	t_node_type					type;
	t_list						*redirs;
	union
	{
		t_simple_cmd			*cmd_node;
		struct s_ast_node		*group_node;
		struct
		{
			struct s_ast_node	*left;
			struct s_ast_node	*right;
		} s_binary_op;
	} u_data;
}								t_ast_node;

t_ast_node						*build_ast(t_list *tokens);
t_ast_node						*parse_and_or(t_list **tokens);
t_ast_node						*parse_pipeline(t_list **tokens);
t_ast_node						*parse_unit(t_list **tokens);
bool							is_command_boundary_ok(t_list *tokens);

void							delete_redirection(void *content);
void							free_list_nodes_only(t_list **lst);
void							free_simple_cmd(t_simple_cmd *cmd_node);
void							free_ast(t_ast_node *root);

t_ast_node						*create_binary_op_node(t_node_type type,
									t_ast_node *left, t_ast_node *right);
void							consume_token(t_list **tokens);
void							*parser_error(t_list *tokens);
t_token_type					peek_token_type(t_list *tokens);

bool							is_redirection(t_token_type type);
t_redir_type					convert_token_to_redir(t_token_type type);
int								is_ambiguous_redirect(t_list *token);
void							print_ambiguous_redirect(t_list *token);

int								create_tmp_argv_list(t_list **tokens,
									t_list **argv_list);
int								add_redir_to_node(t_list **tokens,
									t_ast_node *node);
t_redir							*create_redir_struct(t_list **tokens,
									t_token_type redir_type);
t_ast_node						*parse_simple_command(t_list **tokens);

char							**convert_list_to_argv(t_list *argv_list);
bool							is_simple_cmd_start(t_list *tokens);
bool							heredoc_body_to_expand(t_list *tokens);
t_ast_node						*create_group_node(t_ast_node *sub_ast);
#endif
