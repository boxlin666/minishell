/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:45:10 by helin             #+#    #+#             */
/*   Updated: 2025/08/17 18:24:08 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <stddef.h>
#include "env.h"

/* ------------------------- Redirection (redir) ------------------------ */
typedef enum e_redir_type
{
	R_IN,         /* < */
	R_OUT,        /* > */
	R_OUT_APPEND, /* >> */
	R_HEREDOC     /* << */
} t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;
	char		*target; /* 文件名或 heredoc delimiter（已分配） */
	int		fd;       /* 在 apply 时填写/使用，默认 -1 */
	struct s_redir	*next;
} t_redir;


char *find_cmd_path(char *cmd, t_env *env_list);
void exec_cmd_simple(char *line, t_env *env_list);

#endif