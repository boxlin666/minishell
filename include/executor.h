/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:45:10 by helin             #+#    #+#             */
/*   Updated: 2025/08/06 17:05:43 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <stddef.h>
#include "env.h"

char *find_cmd_path(char *cmd, t_env *env_list);
void exec_cmd_simple(char *line, t_env *env_list);

#endif