/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_heredoc_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 21:43:24 by helin             #+#    #+#             */
/*   Updated: 2025/11/07 12:11:38 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <readline/readline.h>

static int	process_heredoc_line(t_redir *redir, int pipe_fd, char *line,
		t_shell_data *shell_data)
{
	char	*content_to_write;

	if (ft_strcmp(line, redir->filename) == 0)
	{
		free(line);
		return (0);
	}
	if (redir->to_expand)
		content_to_write = expander(line, shell_data);
	else
		content_to_write = ft_strdup(line);
	free(line);
	if (content_to_write)
	{
		write(pipe_fd, content_to_write, ft_strlen(content_to_write));
		free(content_to_write);
	}
	write(pipe_fd, "\n", 1);
	return (1);
}

void	run_heredoc_loop(t_ast_node *ast_root, int pipe_write_fd,
		t_redir *redir, t_shell_data *shell_data)
{
	char	*line;

	line = NULL;
	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (g_signal == SIGINT)
		{
			if (line)
				free(line);
			close(pipe_write_fd);
			free_ast(ast_root);
			free(shell_data->current_pwd);
			free_env_list(shell_data->env_list);
			return ;
		}
		if (process_heredoc_line(redir, pipe_write_fd, line, shell_data) == 0)
			break ;
	}
	close(pipe_write_fd);
	free_ast(ast_root);
	free(shell_data->current_pwd);
	free_env_list(shell_data->env_list);
}
