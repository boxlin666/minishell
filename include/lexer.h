/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 20:53:48 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/29 23:15:24 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "minishell.h"
# include "env.h"
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <dirent.h>
# include "libft.h"

/**
 * @brief Defines the states for the lexer's state machine.
 * NORMAL => The default state, processing regular characters.
 * IN_SINGLE_QUOTE => Inside a single-quoted string ('...').
 * IN_DOUBLE_QUOTE     ///< Inside a double-quoted string ("...").
 */
typedef enum e_state
{
	NORMAL,
	IN_SINGLE_QUOTE,
	IN_DOUBLE_QUOTE,
}	t_state;

/**
 * @brief Defines the various types of tokens recognized by the lexer.
 */
typedef enum e_token_type
{
	UNDEFINED_TOKEN,
	WORD,
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	HEREDOC,
	PIPE,
	AND_OP,
	OR_OP,
	LPAREN,
	RPAREN,
	TOKEN_EOF,
}	t_token_type;

/**
 * @brief Defines the various types of segements recognized by the lexer_refiner
 */
typedef enum e_seg_type
{
	UNDEFINED_SEG_TYPE,
	LITERAL,
	VAR_EXPANSION,
	S_QUOTED_LITERAL,
	D_QUOTED_LITERAL,
	D_QUOTED_VAR
}	t_seg_type;

/*Initial size for buffer inside lexer struct*/
# define INIT_LEX_BUFSIZE 16

/**
 * @brief Represents the state machine for the lexical analysis process.
 * @var head: The head of the linked list storing the final tokens.
 * @var buffer: A dynamically sized buffer for building the current token string.
 * @var buffer_index: The current write position (length) in the buffer.
 * @var buffer_size: The currently allocated size of the buffer.
 * @var state: The current state of the lexer (NORMAL, IN_QUOTE, etc.).
 * @var prev_quoted: A flag to track if the last token came from quotes.
 */
typedef struct s_lexer
{
	t_list	*head;
	char	*buffer;
	int		buffer_index;
	int		buffer_size;
	int		prev_quoted;
	t_state	state;
}	t_lexer;

/**
 * @brief Structure applied in refining lexer process
 */
typedef struct s_refiner
{
	char	*buffer;
	int		buffer_index;
}	t_refiner;

/**
 * @brief A refined, semantic segment of a WORD token, used for expansion.
 * @var seg_type The specific type of the segment (e.g., LITERAL, VAR_EXPANSION).
 * @var content The string content of this segment, with quotes removed.
 */
typedef struct s_segment
{
	t_seg_type	seg_type;
	char		*content;
	char		*str_expand;
}	t_segment;

/**
 * @brief A primary lexical unit (token) produced by the main lexer.
 * @var type The main type of the token (e.g., WORD, PIPE).
 * @var content The original, unmodified string from the input line.
 * @var segments For WORDs, a list of t_segments after refinement.
 * @var result for the final string after expansion.
 */
typedef struct s_token
{
	t_token_type	type;
	char			*content;
	t_list			*segments;
	char			*result;
	char			*wildcard;
	char			*before_wildcard;
	bool			globbing_new_token;
}	t_token;

/**
* @brief expansion structure to follow up 
* the index of src content (before expansion)
* the index of dst content (after expansion)
*/
typedef struct s_expander_index
{
	int		src;
	int		dst;
}	t_expander_index;

typedef struct s_glob
{
	DIR				*dir;
	struct dirent	*entry;
	char			**result;
	int				nbr_file;
}	t_glob;

typedef struct s_glob_lists
{
	t_list	*head_token_list;
	t_list	*prev;
	t_list	*next;
	t_list	*new_token_list;
	t_list	*tail_new_token_list;
}	t_glob_lists;

//lexer_refiner.c
t_list		*create_segments(char *str);

//lexer_refiner_utils.c
int			init_refiner(t_refiner *refiner, char *str);
int			add_seg_node(t_list **segments_head, t_refiner *refiner,
				t_state state);
void		delete_segment(void *content);

//lexer.c
t_list		*refine_token_list(char *cmd_line);
int			check_for_illegal_token(t_list *token_list);

//lexer_state.c
int			lexer_main_loop(char *cmd_line, t_lexer *lexer);

//lexer_token.c
t_token		*create_token_node(char *buffer);
int			add_token_node(t_lexer *lexer, t_token_type token_type);
int			add_single_c_token(t_lexer *lexer, char c_cmd_line);
int			add_double_c_token(t_lexer *lexer,
				char c_cmd_line1, char c_cmd_line2);

//lexer_utils.c
int			init_lexer(t_lexer *lexer);
int			lexer_append_char(t_lexer *lexer, char c_cmd_line);
int			is_single_c_token(char c_cmd_line);
int			is_double_c_token(char c_cmd_line1, char c_cmd_line2);

//lexer_cleanup.c
void		delete_token(void *content);
void		clean_up_lexer(t_lexer *lexer, char *err_msg);

//lexer_expander.c
char		*ft_strjoin_expand(char *s1, char *s2);
t_list		*expand_token_list(t_list *token_list, t_shell_data *shell_data);

//expander_utils.c
int			detect_special_var_str(char *str);
int			get_var_len(char *str);
int			handle_dollar_expansion(char *str, int *i, int *len_str,
				t_shell_data *shell_data);
int			ft_strlen_expand(char *str, t_shell_data *shell_data);

//expander_segment.c
char		*expander(char *src, t_shell_data *shell_data);
int			expander_helper(char *src, char *dst,
				t_expander_index *index, t_shell_data *shell_data);
int			handle_var_normal(char *dst, char *var_name, int *index_dst,
				t_shell_data *shell_data);
int			handle_var_exit_code(int exit_code, int *index_dst, char *dst);

//expander_utils2.c
int			detect_special_var_c(char c);
int			dollar_ended_str(char *str);

//remove_empty_token.c
t_list		*remove_empty_token(t_list *token_list);

//expander_globbing_scan.c
int			count_nbr_file(t_token *cur_token_struct);
void		init_glob_struct(t_token *cur_token_struct,
				t_glob *glob, bool *status);
char		**fill_array_result(t_token *cur_token_struct,
				t_glob *glob, bool *status);
char		**read_files_to_array(t_token *cur_token_struct, bool *status);

//expander_globbing.c
t_list		*create_expanded_token_list(t_list *token_list,
				bool *status);
void		insert_new_token_list(t_glob_lists *glob_list,
				t_list *token_list, bool *status);
t_list		*expand_globbing(t_list *token_list);

//lexer_expander_globbing_utils.c
void		sort_result(char **result);
void		free_result(char **result);
void		free_partial_result(char **result, int filled);
t_list		*convert_argv_to_list(t_list *token_list, char **argv,
				bool *status);
t_token		*create_new_globbing_token(t_list *token_list, char *argv);

//globbing_match.c
int			ft_fnmatch(char *pattern, char *string);

//globbing_check.c
char		*add_backlash(char *str);
bool		should_be_expand(t_list *token_list);

//print_lexer.c
void		print_token_list(t_list *list);

#endif
