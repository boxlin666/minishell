/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_heredoc_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 21:43:24 by helin             #+#    #+#             */
/*   Updated: 2025/11/01 18:44:07 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <termios.h>
#include <readline/readline.h>

void	restore_terminal_for_child(void)
{
	struct termios	term_attrs;

	if (tcgetattr(STDIN_FILENO, &term_attrs) == -1)
	{
		perror("tcgetattr");
		return ;
	}
	term_attrs.c_lflag |= ISIG;
	term_attrs.c_lflag &= ~ECHOCTL;
	if (tcsetattr(STDIN_FILENO, TCSANOW, &term_attrs) == -1)
		perror("tcsetattr");
}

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

void	run_heredoc_loop(t_ast_node *node, int pipe_write_fd, t_redir *redir,
		t_shell_data *shell_data)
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
			free_ast(node);
			free_env_list(shell_data->env_list);
			return ;
		}	
		if (process_heredoc_line(redir, pipe_write_fd, line, shell_data) == 0)
			break ;
	}
	if (line)
		free(line);
	close(pipe_write_fd);
	free_ast(node);
	free_env_list(shell_data->env_list);
}
