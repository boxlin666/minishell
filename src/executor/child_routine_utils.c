/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_routine_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 16:20:52 by yanzhao           #+#    #+#             */
/*   Updated: 2025/11/06 21:02:56 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"

void	clean_up_inherited_ressource(t_ast_node *node, t_exec_ctx *ctx)
{
	if (node)
		free_ast(node);
	if (ctx->shell_data->env_list)
		free_env_list(ctx->shell_data->env_list);
	if (ctx->pid_list)
		ft_lstclear(ctx->pid_list, NULL);
	if (ctx->shell_data->current_pwd)
		free(ctx->shell_data->current_pwd);
}

void	free_envp(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		free(envp[i]);
		i++;
	}
	free(envp);
}

void	handle_non_zero_exit_code(int exit_code, char *path, t_ast_node *node,
		t_exec_ctx *ctx)
{
	free(path);
	clean_up_inherited_ressource(node, ctx);
	exit(exit_code);
}
