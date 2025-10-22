/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:35:34 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 14:12:43 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "xwarp.h"
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

// /**
//  * @brief Traverses the pipe AST and flattens it into a list of nodes.
//  * * For a left-recursive AST like PIPE(PIPE(A, B), C),
//  * this function creates a t_list containing [A, B, C] in order.
//  * The list contains pointers to the t_ast_node structs.
//  *
//  * @param node The current AST node (starts with the top-level PIPE node).
//  * @param cmd_list A pointer to the t_list* that will be built.
//  */
// void flatten_pipeline(t_ast_node *node, t_list **cmd_list)
// {
//     if (node == NULL)
//         return;

//     // Recurse down the left side first
//     if (node->type == NODE_PIPE)
//     {
//         flatten_pipeline(node->data.binary_op.left, cmd_list);
//         // Add the right-hand side node (which could be CMD or GROUP)
//         ft_lstadd_back(cmd_list, ft_lstnew(node->data.binary_op.right));
//     }
//     else
//     {
//         // This is the first command (the bottom-left leaf of the pipe tree)
//         ft_lstadd_back(cmd_list, ft_lstnew(node));
//     }
// }

// /**
//  * @brief Executes a flattened pipeline iteratively.
//  * This is the core of "pipe reuse" and avoids process explosion.
//  *
//  * @param cmd_list    The flattened list of t_ast_node* to execute.
//  * @param shell_data  The shell's environment data.
//  * @param pid_list    The list to add all spawned child PIDs to.
//  * @return int        0 on successful launch, 1 on critical error (pipe/fork).
//  */
// int  execute_pipeline(t_list *cmd_list, t_shell_data *shell_data, t_list **pid_list)
// {
//     t_list  *current_cmd_node = cmd_list;
//     int     fd_in = STDIN_FILENO; // STDIN for the *first* command
//     int     pipe_fd[2];
//     pid_t   pid;

//     while (current_cmd_node)
//     {
//         t_ast_node *ast_node = (t_ast_node *)current_cmd_node->content;
//         int is_last_command = (current_cmd_node->next == NULL);

//         // 1. Create a new pipe, unless we are at the last command
//         if (!is_last_command)
//         {
//             if (pipe(pipe_fd) == -1)
//             {
//                 perror("minishell: pipe");
//                 if (errno == EMFILE || errno == ENFILE)
//                     write(STDERR_FILENO, "minishell: error: Too many open files\n", 38);
//                 // TODO: Here we should kill children we've already started.
//                 return (1); // Critical failure
//             }
//         }

//         // 2. Fork one child process for this command
//         pid = fork();
//         if (pid == -1)
//         {
//             perror("minishell: fork");
//             // TODO: Kill children + close pipe fds
//             return (1); // Critical failure
//         }

//         if (pid == 0)
//         {
//             // --- Child Process ---
//             setup_signal_child();

//             // 3. Connect STDIN (if not the first command)
//             if (fd_in != STDIN_FILENO)
//             {
//                 xdup2(fd_in, STDIN_FILENO);
//                 xclose(fd_in);
//             }

//             // 4. Connect STDOUT (if not the last command)
//             if (!is_last_command)
//             {
//                 xclose(pipe_fd[0]); // Child doesn't read from the *new* pipe
//                 xdup2(pipe_fd[1], STDOUT_FILENO);
//                 xclose(pipe_fd[1]);
//             }

//             // 5. Execute the command
//             if (ast_node->type == NODE_CMD)
//             {
//                 child_routine(ast_node->data.cmd_node, shell_data);
//             }
//             else if (ast_node->type == NODE_GROUP)
//             {
//                 // The child process *becomes* the subshell for the group
//                 t_list *group_pids = NULL;
//                 int status = execute_node(ast_node->data.group_node, shell_data, &group_pids);
//                 if (ft_lstsize(group_pids) > 0)
//                     status = wait_for_children(group_pids);
//                 ft_lstclear(&group_pids, NULL);
//                 exit(status);
//             }
//             exit(127); // Should not be reached
//         }

//         // --- Parent Process ---
//         // 6. Add the new child's PID to the main list
//         ft_lstadd_back(pid_list, ft_lstnew((void *)(long)pid));

//         // 7. Manage file descriptors for the *next* loop iteration
//         if (fd_in != STDIN_FILENO)
//         {
//             xclose(fd_in); // Close the *old* read end

//             // ******** THE FIX IS HERE ********
//             // We must reset fd_in to a safe value after closing it,
//             // otherwise the check after the loop will double-close.
//             fd_in = STDIN_FILENO;
//             // *******************************
//         }

//         if (!is_last_command)
//         {
//             xclose(pipe_fd[1]); // Parent doesn't write
//             fd_in = pipe_fd[0]; // Save the read end for the next child
//         }

//         current_cmd_node = current_cmd_node->next;
//     }

//     // After the loop, the last fd_in (if it existed) has been closed
//     // in the final loop iteration and reset to STDIN_FILENO.
//     // The check below is now safe.
//     if (fd_in != STDIN_FILENO)
//     {
//         // This *should* no longer be reachable, but as a safeguard,
//         // it's fine to leave.
//         xclose(fd_in);
//     }

//     return (0); // Successfully launched all processes
// }
