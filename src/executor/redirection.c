/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:20:09 by helin             #+#    #+#             */
/*   Updated: 2025/09/08 22:10:00 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "executor.h"
#include "parser.h"
#include "xwarp.h"
#include <readline/readline.h>
#include "libft.h"

/**
 * @brief Reads input for a single heredoc and writes it to a pipe.
 * @param redir The heredoc redirection node.
 * @return 0 on success, 1 on failure or interruption.
 */
static int handle_single_heredoc(t_redir *redir)
{
    char *line;
    int pipe_fd[2];

    xpipe(pipe_fd);
    redir->heredoc_fd = pipe_fd[0];

    while(1)
    {
        line = readline("> ");
        if(!line)
            break;
        if(ft_strcmp(line, redir->target) == 0)
        {
            free(line);
            break;
        }
        write(pipe_fd[1], line, ft_strlen(line));
        write(pipe_fd[1], "\n", 1);
        free(line);
    }
    xclose(pipe_fd[1]);
    return (0);
}

int prepare_heredocs(t_cmd *cmd_list, t_shell_data *shell_data)
{
    t_cmd *cmd;
    t_redir *redir;

    (void)shell_data;
    cmd = cmd_list;

    while (cmd)
    {
        redir = cmd->redirs;
        while (redir)
        {
            if(redir->type == REDIR_HEREDOC)
            {
                if(handle_single_heredoc(redir) != 0)
                    return 1;
            }
            redir = redir->next;
        }
        cmd = cmd->next;
    }
    return 0;
}

int	setup_redirections(t_cmd *cmd)
{
	t_redir *redir;
	int fd;

	redir = cmd->redirs;

	while (redir)
	{
		if (redir->type == REDIR_INPUT)
			fd = xopen(redir->target, O_RDONLY, 0644);
		else if (redir->type == REDIR_OUTPUT)
			fd = xopen(redir->target, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		else if (redir->type == REDIR_APPEND)
			fd = xopen(redir->target, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else
		{
			cmd->infile = redir->heredoc_fd;
			redir = redir->next;
			continue ;
		}
		if (redir->type == REDIR_INPUT)
			cmd->infile = fd;
		else
			cmd->outfile = fd;
        redir = redir->next;
    }
    return 0;
}
