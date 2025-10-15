/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:28:58 by helin             #+#    #+#             */
/*   Updated: 2025/10/14 21:17:11 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "executor.h"
#include "libft.h"
#include "minishell.h"
#include "stdio.h"
#include "xwarp.h"
#include <errno.h>
#include <sys/types.h>

/**
 * @brief Checks if a command is a builtin that must run in the parent process.
 *
 * This function checks the command name against a predefined list of builtins
 * that modify the shell's own state (e.g., working directory, environment).
 *
 * @param cmd_node The command node containing the arguments.
 * @return Returns 1 (true) if it's a parent-level builtin, 0 (false) otherwise.
 */
int	is_parent_builtin(t_simple_cmd *cmd_node)
{
	const char	*cmd_name;
	const char	*builtins[] = {"cd", "export", "unset", "exit", NULL};
	int			i;

	if (!cmd_node || !cmd_node->argv || !cmd_node->argv[0])
		return (0);
	cmd_name = cmd_node->argv[0];
	i = 0;
	while (builtins[i])
	{
		if (ft_strcmp(cmd_name, builtins[i]) == 0)
			return (1);
		i++;
	}
	return (0);
}

static pid_t	get_last_pid(t_list *pid_list)
{
	if (!pid_list)
		return (-1);
	while (pid_list->next)
		pid_list = pid_list->next;
	return ((pid_t)(long)pid_list->content);
}

void	handle_special_signal(int status)
{
	int		term_sig;

	term_sig = WTERMSIG(status);
	if (WIFSIGNALED(status))
	{
		if (term_sig == SIGQUIT)
		{
			ft_fprintf(2, "Quit ");
			if (WCOREDUMP(status))
				ft_fprintf(2, "(core dumped)\n");
		}
		else if (term_sig == SIGINT)
			ft_fprintf(2, "\n");
	}
}

/**
 * @brief Waits for all child processes to terminate and returns the status
 * of the last command in the pipeline.
 *
 * This function robustly handles interruptions by signals (EINTR).
 *
 * @param pid_list A list containing the PIDs of all child processes.
 * @return The exit status of the last command.
 */
int wait_for_children(t_list *pid_list)
{
    pid_t   last_pid;
    pid_t   terminated_pid;
    int     status;
    int     last_status;
	bool	signal_msg_printed;

    if (!pid_list)
        return (0);
    last_pid = get_last_pid(pid_list);
    last_status = 0;
	signal_msg_printed = false;
    // The main loop to reap all child processes.
    while (1)
    {
        // Wait for any child process.
        terminated_pid = waitpid(-1, &status, 0);

        // Condition 1: An error occurred.
        if (terminated_pid == -1)
        {
            // If the error was an interruption by a signal, just continue waiting.
            if (errno == EINTR)
                continue;
            // For any other error (e.g., ECHILD - no more children), break the loop.
            break;
        }

        // Condition 2: This is the same as `terminated_pid <= 0`, but clearer.
        // waitpid returns 0 if WNOHANG is used, but here it means no children left.
        if (terminated_pid == 0)
            break;
		if (WIFSIGNALED(status) && !signal_msg_printed)
		{
			handle_special_signal(status);
			signal_msg_printed = true;
		}
        // If the terminated process is the last one in the pipeline,
        // we extract its status code.
        if (terminated_pid == last_pid)
        {
            if (WIFEXITED(status))
                last_status = WEXITSTATUS(status);
            else if (WIFSIGNALED(status))
			    last_status = 128 + WTERMSIG(status);
        }
    }
    return (last_status);
}

/**
 * @brief Main entry point for the AST executor.
 * Orchestrates heredoc preparation, execution, and waiting for children.
 * @param ast_root The root of the Abstract Syntax Tree.
 * @param shell_data The main shell data structure.
 * @return The exit status of the last executed command.
 */
int	executor(t_ast_node *ast_root, t_shell_data *shell_data)
{
	t_list	*pid_list;
	int		status;

	pid_list = NULL;
	setup_signal_non_interactive();
	if(!ast_root)
		return 0;
	if (ast_root->type == NODE_CMD
		&& is_parent_builtin(ast_root->data.cmd_node))
		return (exec_builtin(ast_root->data.cmd_node->argv, shell_data));
	status = execute_node(ast_root, shell_data, &pid_list);
	if (status != 0) // An error occurred during setup/forking.
	{
		// Clean up any PIDs that might have been created before the error.
		wait_for_children(pid_list); // Wait for any stray processes
		ft_lstclear(&pid_list, NULL);
		return (status); // Return the specific error code.
	}
	// 3. Wait for all forked child processes to complete.
	status = wait_for_children(pid_list);
	setup_signal_interactive();
	// 4. Clean up the PID list to prevent memory leaks.
	ft_lstclear(&pid_list, NULL); // CRITICAL: This must be enabled.
	// 5. Return the actual final status of the command pipeline.
	return (status);
}
