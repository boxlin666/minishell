/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:41:32 by helin             #+#    #+#             */
/*   Updated: 2025/09/17 20:17:45 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
#define PARSER_H

# include "lexer.h"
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
	int				heredoc_fd; /**< the pipe ofheredoc  */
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

#endif