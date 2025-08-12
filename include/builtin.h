/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 15:29:06 by helin             #+#    #+#             */
/*   Updated: 2025/08/12 16:31:53 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "env.h"

/* echo - 输出参数到标准输出 */
int	builtin_echo(char **argv);

/* cd - 切换当前工作目录 */
int	builtin_cd(char **argv, t_env **env_list);

/* pwd - 打印当前工作目录 */
int	builtin_pwd(void);

/* export - 添加或修改环境变量 */
int	builtin_export(char **argv, t_env **env_list);

/* unset - 删除环境变量 */
int	builtin_unset(char **argv, t_env **env_list);

/* env - 显示所有环境变量 */
int	builtin_env(t_env *env_list);

/* exit - 退出 minishell */
int	builtin_exit(char **argv);

#endif