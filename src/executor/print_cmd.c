/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 08:40:33 by helin             #+#    #+#             */
/*   Updated: 2025/10/02 08:41:58 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "libft.h"  

/**
 * @brief Prints the details of all redirections in a list.
 * This is a helper function for print_simple_cmd.
 * @param redirs Pointer to the head of the redirections list.
 */
static void print_redirections(t_list *redirs)
{
    t_list  *node;
    t_redir *redir;
    int     i;

    // Start iterating from the beginning of the list.
    node = redirs;
    i = 0;
    // Loop until we reach the end of the list.
    while (node != NULL)
    {
        // Get the redirection object from the list node.
        redir = (t_redir *)node->content;
        printf("    Redir [%d]: ", i++);
        
        // Print the redirection symbol based on its type.
        if (redir->type == REDIR_INPUT)
            printf("< (Input)  ");
        else if (redir->type == REDIR_OUTPUT)
            printf("> (Output) ");
        else if (redir->type == _REDIR_APPEND)
            printf(">> (Append)");
        else if (redir->type == REDIR_HEREDOC)
            printf("<< (Heredoc)");
        
        // Print the associated filename or delimiter.
        printf(" | Filename/Delimiter: \"%s\"\n", redir->filename);
        
        // Move to the next redirection in the list.
        node = node->next;
    }
}

/**
 * @brief Prints all information contained within a t_simple_cmd struct.
 * A very useful function for debugging the parser and executor.
 * @param cmd Pointer to the t_simple_cmd struct to print.
 * @param index The index of the command in a pipeline (e.g., 0 for the first).
 */
void    print_simple_cmd(t_simple_cmd *cmd, int index)
{
    int i;

    // Print a header for the command, making the output easy to read.
    printf("\n---------- DEBUG: Simple Command [%d] ----------\n", index);

    // Defensive check: if the command pointer is NULL, we can't proceed.
    if (cmd == NULL)
    {
        printf("  (Command is NULL)\n");
        printf("--------------------------------------------\n");
        return;
    }

    // Print basic command information.
    printf("  Path: %s\n", cmd->path ? cmd->path : "(null)");
    printf("  Is Builtin: %s\n", cmd->is_builtin ? "Yes" : "No");

    // Print the argument vector (argv).
    printf("  Arguments (argv):\n");
    if (cmd->argv == NULL)
    {
        printf("    (argv is NULL)\n");
    }
    else
    {
        i = 0;
        // Loop through the array until the NULL terminator is found.
        while (cmd->argv[i] != NULL)
        {
            printf("    argv[%d]: \"%s\"\n", i, cmd->argv[i]);
            i++;
        }
    }

    // Print all associated redirections using the helper function.
    printf("  Redirections:\n");
    if (cmd->redirs == NULL)
    {
        printf("    (No redirections)\n");
    }
    else
    {
        print_redirections(cmd->redirs);
    }
    
    // Print runtime state information (useful after execution starts).
    printf("  Runtime Info:\n");
    printf("    PID: %d\n", cmd->pid);
    printf("    Infile FD: %d\n", cmd->infile);
    printf("    Outfile FD: %d\n", cmd->outfile);

    // Print a footer to cleanly separate this command's info from the next.
    printf("--------------------------------------------\n");
}
