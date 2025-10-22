/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_heredocs_ast.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:44:31 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 14:13:02 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>
#include "executor.h"
#include "lexer.h"
#include "signals.h"
#include <termios.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <readline/readline.h>

// /**
//  * @brief Restores the default terminal attributes for a child process.
//  * @details Readline puts the terminal in a special mode. A forked child
//  * inherits this state. To avoid printing "^C" or "^\" in heredoc mode,
//  * and handle signal correctely.
//  * we need to reset the terminal into default mode.
//  * To ensure that:
//  *   1. The child process can respond to signals like Ctrl+C (SIGINT) and Ctrl+\ (SIGQUIT),
//  *   2. Control characters like ^C and ^\ are not printed to the terminal,
//  * we adjust the terminal attributes:
//  *
//  * - tcgetattr(): Get the current terminal settings.
//  * - ISIG: Enable signal generation so the child can handle Ctrl+C/Ctrl+\ signals.
//  * - ~ECHOCTL: Disable printing of control characters for a cleaner heredoc experience.
//  * - tcsetattr(): Apply the updated terminal attributes immediately.
//  */

// void restore_terminal_for_child(void)
// {
//     struct termios  term_attrs;

//     if (tcgetattr(STDIN_FILENO, &term_attrs) == -1)
//     {
//         perror("tcgetattr");
//         return;
//     }
//     term_attrs.c_lflag |= ISIG;
//     term_attrs.c_lflag &= ~ECHOCTL;
//     if (tcsetattr(STDIN_FILENO, TCSANOW, &term_attrs) == -1)
//         perror("tcsetattr");
// }

// void    run_heredoc_loop(int pipe_write_fd, t_redir *redir, t_shell_data *shell_data)
// {
//     char    *line;
//     char    *content_to_write;
//     size_t   content_len;

//     while (1)
//     {
//         write(1, "> ", 2);
//         line = get_next_line(STDIN_FILENO);
//         if (!line) // EOF (Ctrl+D) is the signal to stop
//             break ;

//         // Calculate the length of the line, excluding the potential trailing newline
//         content_len = ft_strlen(line);
//         if (content_len > 0 && line[content_len - 1] == '\n')
//             content_len--;

//         // Check if the line is the delimiter
//         if (ft_strncmp(line, redir->filename, content_len) == 0
//             && redir->filename[content_len] == '\0')
//         {
//             free(line);
//             break ;
//         }

//         // Temporarily null-terminate the line to process its content
//         line[content_len] = '\0';

//         // Expand variables if the expand flag is set, otherwise duplicate the content
//         if (redir->to_expand)
//             content_to_write = expander(line, -1, shell_data); // Note: status is hardcoded
//         else
//             content_to_write = ft_strdup(line);

//         // Write the processed content to the pipe, followed by a newline
//         if (content_to_write)
//         {
//             // For robust code, the return value of write should be checked
//             write(pipe_write_fd, content_to_write, ft_strlen(content_to_write));
//             free(content_to_write);
//         }
//         write(pipe_write_fd, "\n", 1);

//         // Free the original line read from readline/GNL
//         free(line);
//     }
//     // Close the write-end of the pipe; the read-end will be used later
//     close(pipe_write_fd);
//     exit(0);
// }

/**
 * @brief Handles a single here-document redirection, with variable expansion.
 *
	* This function creates a pipe and reads from stdin. Based on the redir->to_expand
 * flag (set during parsing), it either expands variables in each line before
 * writing to the pipe or writes the line literally. It also fixes memory leaks
 * and double-free bugs from the previous version.
 *
 * @param redir The redirection structure for the heredoc.
 * @param shell_data The main shell data structure.
 * @return 0 on success, -1 on failure.
 */
// static int  handle_single_heredoc(t_redir *redir, t_shell_data *shell_data)
// {
//     int     pipe_fds[2];
//     pid_t   pid;
//     int     status;

//     // Create a pipe to store the heredoc content
//     if (pipe(pipe_fds) == -1)
//         return (perror("pipe"), -1);
//     setup_signal_wait_heredoc();
//     pid = fork();
//     if (pid == -1)
//         return (-1);
//     if (pid == 0)
//     {
//         restore_terminal_for_child();
//         setup_signal_heredoc();
//         close(pipe_fds[0]);
//         run_heredoc_loop(pipe_fds[1], redir, shell_data);
//         exit(0);
//     }
//     close(pipe_fds[1]);
//     waitpid(pid, &status, 0);
//     setup_signal_interactive();
//     if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
//     {
//         write(1, "\n", 1);
//         close(pipe_fds[0]);
//         return (-1);
//     }
//     if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
//     {
//     //    redir->heredoc_fd = pipe_fds[0];
//        return (0);
//     }
//     close(pipe_fds[0]);
//     return (-1);
// }

/**

	* @brief Iterates through all redirections of a simple command and processes heredocs.
 * * @param cmd The simple command node whose redirections are to be processed.
 * @param shell_data The main shell data structure.
 * @return 0 on success, non-zero on failure.
 */
// static int	process_cmd_heredocs(t_simple_cmd *cmd, t_shell_data *shell_data)
// {
// 	t_list	*current_redir_node;
// 	t_redir	*redir;

// 	if (!cmd || !cmd->redirs)
// 		return (0); // Nothing to do.
// 	current_redir_node = cmd->redirs;
// 	while (current_redir_node)
// 	{
// 		redir = (t_redir *)current_redir_node->content;
// 		// If the redirection is a heredoc, handle it.
// 		if (redir->type == REDIR_HEREDOC)
// 		{
// 			// The heredoc_fd is initialized to -1. If it's still -1, we process it.
// 			// This prevents re-processing if the function were ever called multiple times.
// 			if (redir->heredoc_fd == -1)
// 			{
// 				if (handle_single_heredoc(redir, shell_data) != 0)
// 					return (1); // An error occurred. Propagate it up.
// 			}
// 		}
// 		current_redir_node = current_redir_node->next;
// 	}
// 	return (0); // SUCCESS
// }

/**
 * @brief Traverses the AST pre-order to handle all heredocs sequentially.
 * @param node The current node in the AST.
 * @param shell_data The main shell data structure.
 * @return 0 on success, non-zero on interruption or error.
 */
int	prepare_heredocs_ast(t_ast_node *node, t_shell_data *shell_data)
{
	if (!node)
		return (0); // SUCCESS
	// Pre-order traversal: process the node first, then its children.
	// This is crucial for heredocs to be processed in the order they appear.
	// If it's a command, process its heredocs.
	if (node->type == NODE_CMD)
	{
		// if (process_cmd_heredocs(node->data.cmd_node, shell_data) != 0)
			return (1); // ERROR
	}
	else if (node->type == NODE_PIPE || node->type == NODE_AND
		|| node->type == NODE_OR)
	{
		// Recurse on the left child. If it fails, stop immediately.
		if (prepare_heredocs_ast(node->data.binary_op.left, shell_data) != 0)
			return (1);
		// Recurse on the right child.
		if (prepare_heredocs_ast(node->data.binary_op.right, shell_data) != 0)
			return (1);
	}
	return (0); // SUCCESS
}
