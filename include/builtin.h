/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 15:29:06 by helin             #+#    #+#             */
/*   Updated: 2025/08/12 19:02:43 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "env.h"

typedef struct s_builtin
{
    const char  *name;  // builtin 名称
    int         (*func)(char **argv, t_env **env_list); 
}   t_builtin;

/* echo - 输出参数到标准输出 */
int	builtin_echo(char **argv, t_env **env_list);

/* cd - 切换当前工作目录 */
int	builtin_cd(char **argv, t_env **env_list);

/* pwd - 打印当前工作目录 */
int	builtin_pwd(char **argv, t_env **env_list);

/* export - 添加或修改环境变量 */
int	builtin_export(char **argv, t_env **env_list);

/* unset - 删除环境变量 */
int	builtin_unset(char **argv, t_env **env_list);

/* env - 显示所有环境变量 */
int	builtin_env(char **argv, t_env **env_list);

/* exit - 退出 minishell */
int	builtin_exit(char **argv, t_env **env_list);

int is_builtin(const char *cmd);

int exec_builtin(char **argv, t_env **env_list);

#endif