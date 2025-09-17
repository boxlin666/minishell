/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:28:58 by helin             #+#    #+#             */
/*   Updated: 2025/09/08 22:09:47 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include <unistd.h>
#include "xwarp.h"
#include <stdbool.h>
#include "libft.h"
#include "builtin.h"

bool is_parent_builtin(t_cmd *cmd);
/**
 * @brief Main entry point for the executor.
 * It orchestrates the entire execution process from command preparation
 * to waiting for child processes.
 * @param cmd_list The head of the command linked list (the pipeline).
 * @param shell_data The main shell data structure.
 * @return The exit status of the last command in the pipeline.
 */
int	executor(t_cmd *cmd_list, t_shell_data *shell_data)
{
    int status;
    t_cmd *current_cmd;
    int pipe_fd[2];
    int in_fd;

    if(!cmd_list)
        return 0;
    if(prepare_heredocs(cmd_list, shell_data) != 0)
        return (130);
    if(!cmd_list->next && is_parent_builtin(cmd_list))
        return execute_parent_builtin(cmd_list, shell_data);

    in_fd = STDIN_FILENO;
    current_cmd = cmd_list;
    while(current_cmd)
    {
        if(current_cmd->next)
            xpipe(pipe_fd);
        current_cmd->pid = xfork();
        if(current_cmd->pid == 0)
            child_routine(current_cmd, shell_data, in_fd, pipe_fd);
        if(in_fd != STDIN_FILENO)
            xclose(in_fd);
        if(current_cmd->next)
        {
            xclose(pipe_fd[1]);
            in_fd = pipe_fd[0];
        }
        current_cmd = current_cmd->next;
    }
    status = wait_for_pipeline(cmd_list);
    return (status);
}

bool is_parent_builtin(t_cmd *cmd)
{
    if(!cmd || !cmd->argv || !cmd->argv[0])
        return false;
    char *cmd_name = cmd->argv[0];
    if(ft_strcmp(cmd_name, "cd") == 0 || ft_strcmp(cmd_name, "export") == 0 ||
        ft_strcmp(cmd_name, "unset") == 0 || ft_strcmp(cmd_name, "exit") == 0)
        return true;
    return false;
}

void child_routine(t_cmd *cmd, t_shell_data *shell_data, int in_fd, int pipe_fd[2])
{
    char **envp_array;

    if(in_fd != STDIN_FILENO)
    {
        xdup2(in_fd, STDIN_FILENO);
        xclose(in_fd);
    }
    if(cmd->next)
    {
        xclose(pipe_fd[0]);
        xdup2(pipe_fd[1], STDOUT_FILENO);
        xclose(pipe_fd[1]);
    }
    if(setup_redirections(cmd) != 0)
        exit(1); // need to perror? or error exit
    
    if(cmd->infile != STDIN_FILENO)
        xdup2(cmd->infile, STDIN_FILENO);
    if(cmd->outfile != STDOUT_FILENO)
        xdup2(cmd->outfile, STDOUT_FILENO);
        
    if(cmd->is_builtin)
        exit(exec_builtin(cmd->argv, &shell_data->env_list));
    else
    {
        envp_array = env_to_envp(shell_data->env_list);
        execve(cmd->path, cmd->argv, envp_array);
        perror(cmd->argv[0]);
        exit(127);
    }
}
