/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:36:40 by helin             #+#    #+#             */
/*   Updated: 2025/09/07 22:02:05 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "parser.h"
#include "xwarp.h"
#include <unistd.h>
#include "builtin.h"

/**
 * @brief Executes a built-in that must run in the parent process.
 * It temporarily redirects I/O, runs the built-in, and then restores I/O.
 */

int execute_parent_builtin(t_cmd *cmd, t_shell_data *shell_data)
{
    int saved_stdin;
    int saved_stdout;
    int status;

    saved_stdin = xdup(STDIN_FILENO);
    saved_stdout = xdup(STDOUT_FILENO);

    if(setup_redirections(cmd) == -1)
    {
        xdup2(saved_stdin, STDIN_FILENO);
        xdup2(saved_stdout, STDOUT_FILENO);
        xclose(saved_stdin);
        xclose(saved_stdout);
        return 1;
    }
    xdup2(cmd->infile, STDIN_FILENO);
    xdup2(cmd->outfile, STDOUT_FILENO);
    status = exec_builtin(cmd->argv, &shell_data->env_list);
    xdup2(saved_stdin, STDIN_FILENO);
    xdup2(saved_stdout, STDOUT_FILENO);
    xclose(saved_stdin);
    xclose(saved_stdout);
    if(cmd->infile != STDIN_FILENO)
        xclose(cmd->infile);
    if(cmd->outfile != STDOUT_FILENO)
        xclose(cmd->outfile);
    return (status);
}

/**
 * @brief Waits for all child processes in a pipeline to complete.
 * It iterates through the command list and calls waitpid for each PID.
 * @return The exit status of the very last command in the pipeline.
 */
int	wait_for_pipeline(t_cmd *cmd_list)
{
	t_cmd	*cmd;
	int		status;
	int		last_status;

	cmd = cmd_list;
	last_status = 0;
	while (cmd)
	{
		if (cmd->pid > 0) // Only wait for valid, forked PIDs.
		{
			waitpid(cmd->pid, &status, 0);
			if (WIFEXITED(status))
				last_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status)) // If process was killed by a signal
				last_status = 128 + WTERMSIG(status);
		}
		cmd = cmd->next;
	}
	return (last_status);
}
