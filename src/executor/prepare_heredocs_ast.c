/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_heredocs_ast.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:44:31 by helin             #+#    #+#             */
/*   Updated: 2025/09/19 21:44:51 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/**
 * @brief Traverses the AST pre-order to handle all heredocs sequentially.
 * @param node The current node in the AST.
 * @param shell_data The main shell data structure.
 * @return 0 on success, non-zero on interruption (e.g., Ctrl+C).
 */
int prepare_heredocs_ast(t_ast_node *node, t_shell_data *shell_data)
{
    if (!node)
        return (0); // SUCCESS
    
    // If it's a command, process its heredocs.
    if (node->type == NODE_CMD)
    {
        // Assume you have a function that iterates through a command's
        // redirections and processes any heredocs.
        // if (process_cmd_heredocs(node->data.cmd_node, shell_data) != 0)
        //     return (1); // ERROR
    }

    // Recurse on children. For binary operators, process left then right.
    if (node->type == NODE_PIPE || node->type == NODE_AND || node->type == NODE_OR)
    {
        if (prepare_heredocs_ast(node->data.binary_op.left, shell_data) != 0)
            return (1);
        if (prepare_heredocs_ast(node->data.binary_op.right, shell_data) != 0)
            return (1);
    }
    return (0);
}