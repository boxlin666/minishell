/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:41:32 by helin             #+#    #+#             */
/*   Updated: 2025/08/11 14:43:19 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
#define PARSER_H

#include "executor.h"

/* ---------------------------- Command (命令) -------------------------- */
/* 单个命令：argv（NULL 结尾）、重定向链表、可选已解析 path */
typedef struct s_command
{
	char		**argv;   /* NULL 结尾的数组，parser 负责分配 */
	int		argc;
	t_redir		*redirs;
	char		*path;    /* 可在 executor 中缓存解析后的程序路径 */
	struct s_command	*next; /* pipeline 中的下一个命令 */
} t_command;

#endif