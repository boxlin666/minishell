/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 21:50:45 by helin             #+#    #+#             */
/*   Updated: 2025/10/28 19:50:37 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include "errno.h"
#include "executor.h"
#include "libft.h"
#include "utils.h"
#include "xwarp.h"
#include <sys/stat.h>
#include <unistd.h>

int			setup_redirections(t_simple_cmd *cmd);

/**
 * @brief Handles errors after execve fails, prints a message, and exits.
 * This function does not return.
 * @param path The full path to the command that failed.
 * @param argv The argument vector, argv[0] is the command name.
 * @param envp The environment pointer array to be freed.
 */
static void	handle_exec_error(char *path, char **argv, char **envp)
{
	// Print a standardized error message to STDERR.
	// Format: minishell: command_name: error_string
	ft_fprintf(2, "minishell: %s: %s\n", argv[0], strerror(errno));
	// Free allocated resources before exiting.
	free(path);
	// free_string_array(envp); // You should have a function to free char**
	(void)envp;
	// Exit with the appropriate status code based on the error.
	if (errno == ENOENT)
	{
		// ENOENT: No such file or directory.
		// This can mean the command itself is not found, or a script
		// interpreter is not found. The standard exit code is 127.
		exit(CMD_NOT_FOUND);
	}
	if (errno == EACCES)
	{
		// EACCES: Permission denied.
		// This usually means the file is not executable.
		// The standard exit code is 126.
		exit(CMD_NOT_EXECUTE);
	}
	// For all other errors (e.g., ENOMEM), exit with a generic failure code.
	exit(EXIT_FAILURE);
}

/**
 * @brief This is a suggested helper function to centralize path validation.
 * It checks if a path is valid, not a directory, and executable.
 * @return 0 on success, or the corresponding error code on failure.
 */
static int	validate_path(const char *path, const char *cmd_name)
{
    struct stat path_stat;

    // First, check if the path even exists.
    if (stat(path, &path_stat) != 0)
    {
        // If stat fails, it means the file/directory doesn't exist.
        ft_fprintf(2, "minishell: %s: No such file or directory\n", cmd_name);
        return (127);
    }

    // Next, check if the path points to a directory.
    if (S_ISDIR(path_stat.st_mode) )
    {
        ft_fprintf(2, "minishell: %s: Is a directory\n", cmd_name);
        return (126); // Standard exit code for "cannot execute"
    }

    // Finally, check for execute permissions for the user.
    if (access(path, X_OK) != 0)
    {
        ft_fprintf(2, "minishell: %s: Permission denied\n", cmd_name);
        return (126); // Standard exit code for "cannot execute"
    }

    // If all checks pass, return 0 for success.
    return (0);
}

static void	prepare_and_execute(t_ast_node *node, t_simple_cmd *cmd, t_shell_data *shell_data)
{
	char	*path;
	char	**envp;
	int		exit_code;

	if (cmd->argv == NULL || cmd->argv[0] == NULL)
	{
		exit(EXIT_SUCCESS);
	}
	// Step 1: Resolve the path.
	// If command contains a '/',
	//	treat it as a direct path (relative or absolute).

	if (ft_strchr(cmd->argv[0], '/'))
		path = ft_strdup(cmd->argv[0]);
	else
	{ // Otherwise, search for the command in PATH (or CWD if PATH is unset).
		path = find_cmd_path(cmd->argv[0], shell_data->env_list);
	}
	// Step 2: Validate the path.
	// If path is NULL, it means find_cmd_path failed to find it.
	if (!path  || ft_strcmp(cmd->argv[0], ".") == 0 || ft_strcmp(cmd->argv[0], "..") == 0)
	{
		ft_fprintf(2, "minishell: %s: command not found\n", cmd->argv[0]);
		free_ast(node);
		free_env_list(shell_data->env_list);
		// free_all_child_resources(...)
		exit(CMD_NOT_FOUND);
	}
	// Centralized validation for both direct and searched paths.
	exit_code = validate_path(path, cmd->argv[0]);
	if (exit_code != 0)
	{
		free(path);
		free_ast(node);
		free_env_list(shell_data->env_list);
		// free_all_child_resources(...)
		exit(exit_code);
	}
	// Step 3: Prepare environment and execute.
	envp = env_to_envp(shell_data->env_list);
	if (!envp)
	{
		free(path);
		free_ast(node);
		free_env_list(shell_data->env_list);
		perror("minishell: envp allocation");
		exit(EXIT_FAILURE);
	}
	execve(path, cmd->argv, envp);
	// If execve returns, it's an error.
	free_ast(node);
	free_env_list(shell_data->env_list);
	handle_exec_error(path, cmd->argv, envp);
}

/**
 * @brief (修正版) 在 forked 子进程中运行的主程序。
 *
 * 假定: STDIN_FILENO 和 STDOUT_FILENO 已经被调用者
 * 通过 dup2(ctx->in_fd/out_fd, ...) 设置完毕。
 *
 * 职责: 1. 检查是否为空命令 (如 '> file')
 * 2. 区分内置 (builtin) 和外部 (execve) 命令
 * 3. 调用 exec_builtin 或 prepare_and_execute
 *
 * @param cmd 要执行的命令
 * @param shell_data Shell 数据 (用于 env_list 和 $?)
 */
void    child_routine(t_ast_node *node, t_simple_cmd *cmd, t_exec_ctx *ctx, int original_fds[2])
{
    int status;

    // 检查是否没有命令 (例如 '>', '>> file', '< file')
    // 这个检查非常好, 完全正确。
    if (!cmd->argv || !cmd->argv[0])
    {
		free_ast(node);
		free_env_list(ctx->shell_data->env_list);
        // I/O 重定向已经成功 (文件已创建/截断)
        // 按照 bash 行为, 成功退出
        exit(0);
    }

    // --- 关键修复：信号处理 ---
    // 你加的这三行非常正确！
    // 确保子进程（如 'yes'）能被 SIGPIPE 正常终止。
    signal(SIGINT, SIG_DFL);
    signal(SIGQUIT, SIG_DFL);
    signal(SIGPIPE, SIG_DFL);

    // 如果是内置命令 (echo, pwd, env, export (在管道中))
    // (这里假定你的上层架构已经处理了不需要 fork 的 builtins,
    //  例如 'cd', 'exit', 'unset' 等, 它们不应该进入 child_routine)
    if (is_builtin(cmd->argv[0]))
    {
        // 在子进程中执行 builtin (例如 `pwd | wc`)
        status = exec_builtin(node, cmd->argv, ctx, original_fds);
		free_ast(node);
		free_env_list(ctx->shell_data->env_list);
		ft_lstclear(ctx->pid_list, NULL);
        exit(status); // 执行完毕, 子进程必须退出
    }
    else
    {
        // 否则, 准备并执行外部命令
        prepare_and_execute(node, cmd, ctx->shell_data);

        // ---【严重 Bug 修复】---
        // 如果 prepare_and_execute 返回了, 只能意味着 execve 失败了。
        // (例如 "command not found" 或 "Permission denied")
        //
        // 子进程 *必须* 在这里退出！否则它将变成“僵尸”或“孤儿”
        // 并返回到 fork 后的父进程逻辑中，导致混乱。
        //
        // 你的 prepare_and_execute 内部应该已经打印了错误消息。
        // 我们在这里使用 127 退出码，这是 shell 对 "command not found"
        // 的标准退出码。
        exit(127);
    }
}
