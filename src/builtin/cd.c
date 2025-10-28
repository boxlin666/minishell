/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:13:50 by helin             #+#    #+#             */
/*   Updated: 2025/10/28 15:39:21 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <linux/limits.h>
#include "xwarp.h"
#include "libft.h"

/*
** 辅助函数：打印cd命令的错误
*/
static int	cd_error(char *path)
{
	ft_fprintf(2, "minishell: cd: %s: %s\n", path, strerror(errno));
	return (1);
}

/*
** 核心函数：获取目标路径
** 这个函数将cd的逻辑分离，专门用来确定我们到底要去哪个目录。
** 这样主函数会非常清晰。
*/
static char	*get_target_path(char **argv, t_shell_data *shell_data)
{
	t_env	*env_var;

	// 情况1: "cd" 或 "cd ~" -> 前往 HOME 目录
	if (argv[1] == NULL || ft_strcmp(argv[1], "~") == 0)
	{
		env_var = env_get(shell_data->env_list, "HOME");
		if (env_var == NULL || env_var->value == NULL)
		{
			ft_fprintf(2, "minishell: cd: HOME not set\n");
			return (NULL);
		}
		return (env_var->value);
	}
	// 情况2: "cd -" -> 前往 OLDPWD 目录
	if (ft_strcmp(argv[1], "-") == 0)
	{
		env_var = env_get(shell_data->env_list, "OLDPWD");
		if (env_var == NULL || env_var->value == NULL)
		{
			ft_fprintf(2, "minishell: cd: OLDPWD not set\n");
			return (NULL);
		}
		// 成功执行 "cd -" 后，需要将新路径打印到 stdout
		ft_putendl_fd(env_var->value, 1);
		return (env_var->value);
	}
	// 情况3: "cd <path>" -> 前往指定路径
	return (argv[1]);
}

/*
** 主函数：内建命令 cd 的实现
*/
int	builtin_cd(char **argv, t_exec_ctx *ctx)
{
	char	old_pwd[PATH_MAX];
	char	new_pwd[PATH_MAX];
	char	*target_path;

	// 1. 预先检查参数数量，这是第一道防线
	if (argv[1] && argv[2])
	{
		ft_fprintf(2, "minishell: cd: too many arguments\n");
		ft_lstclear(ctx->pid_list, NULL);
		return (1);
	}
	// 2. 保存当前目录作为 OLDPWD 的候选值。必须检查 getcwd 的返回值
	if (getcwd(old_pwd, sizeof(old_pwd)) == NULL)
	{
		perror("minishell: cd: getcwd");
		ft_lstclear(ctx->pid_list, NULL);
		return (1);
	}
	// 3. 使用辅助函数获取目标路径，使逻辑清晰
	target_path = get_target_path(argv, ctx->shell_data);
	if (target_path == NULL)
		return (ft_lstclear(ctx->pid_list, NULL), 1); // get_target_path 内部已经打印了错误信息
	// 4. 执行目录切换，并进行严格的错误检查
	if (chdir(target_path) != 0)
		return (ft_lstclear(ctx->pid_list, NULL), cd_error(target_path));
	// 5. 切换成功后，获取新的当前目录路径
	if (getcwd(new_pwd, sizeof(new_pwd)) == NULL)
	{
		perror("minishell: cd: getcwd");
		return (ft_lstclear(ctx->pid_list, NULL), 1);
	}
	// 6. 更新 PWD 和 OLDPWD 环境变量
	env_set(&ctx->shell_data->env_list, "OLDPWD", old_pwd);
	env_set(&ctx->shell_data->env_list, "PWD", new_pwd);
	return (ft_lstclear(ctx->pid_list, NULL), 0);
}
