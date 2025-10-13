/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:27:22 by helin             #+#    #+#             */
/*   Updated: 2025/10/13 11:40:31 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h" // Assumed to contain all necessary struct definitions
#include <stdio.h>

// No changes needed for this helper function.
static void print_indent(int depth)
{
    int i = 0;
    while (i < depth)
    {
        // Using "  " for each level of depth for a clear visual hierarchy.
        printf("  ");
        i++;
    }
}

// No changes needed for this helper function.
static const char *get_node_type_str(t_node_type type)
{
    if (type == NODE_CMD)
        return ("CMD");
    if (type == NODE_PIPE)
        return ("PIPE");
    if (type == NODE_AND)
        return ("AND (&&)");
    if (type == NODE_OR)
        return ("OR (||)");
    if (type == NODE_GROUP)
        return ("GROUP()");
    return ("INVALID");
}

/**
 * @brief  [NEW HELPER] Returns the string representation for a redirection type.
 * @param  type The redirection type enum.
 * @return A string literal (e.g., "<", ">>").
 */
static const char *get_redir_type_str(t_redir_type type)
{
    if (type == REDIR_INPUT)
        return ("<");
    if (type == REDIR_OUTPUT)
        return (">");
    if (type == _REDIR_APPEND)
        return (">>");
    if (type == REDIR_HEREDOC)
        return ("<<");
    return ("?"); // Should not happen
}

/**
 * @brief [IMPROVED] Prints the details of a simple command node.
 * Now prints redirections in a compact, indented format.
 */
static void print_simple_cmd(t_simple_cmd *cmd, int depth)
{
    int i;
    t_list *redir_node;
    t_redir *redir;

    if (!cmd)
        return;
    // Print the command and its arguments in a single line.
    printf(" [");
    i = 0;
    if (cmd->argv)
    {
        while (cmd->argv[i])
        {
            printf("\"%s\"", cmd->argv[i]);
            if (cmd->argv[i + 1])
                printf(", ");
            i++;
        }
    }
    printf("]\n");

    // Print all redirections associated with this command, with increased indentation.
    redir_node = cmd->redirs;
    while (redir_node)
    {
        redir = (t_redir *)redir_node->content;
        print_indent(depth + 1); // Indent redirections further.
        printf("REDIR: %s \"%s\" (expand: %s, heredoc_fd: %d)\n",
               get_redir_type_str(redir->type),
               redir->filename,
               redir->to_expand ? "true" : "false",
               redir->heredoc_fd);
        redir_node = redir_node->next;
    }
}

/**
 * @brief [IMPROVED] Recursively prints the AST with a more intuitive tree structure.
 */
static void print_ast_recursive(t_ast_node *node, int depth)
{
    if (!node)
        return; // Simplified base case.

    // 1. Print the current node's info with proper indentation.
    print_indent(depth);
    printf("NODE: %s", get_node_type_str(node->type));

    // 2. Handle different node types.
    if (node->type == NODE_CMD)
    {
        // For command nodes, print their details and stop recursion.
        print_simple_cmd(node->data.cmd_node, depth);
    }
    else // For operator nodes (PIPE, AND, OR)
    {
        printf("\n"); // Newline after the operator type.
        // Recurse on children with increased depth.
        // This creates a more natural tree view without extra "L:"/"R:" lines.
        print_ast_recursive(node->data.binary_op.left, depth + 1);
        print_ast_recursive(node->data.binary_op.right, depth + 1);
    }
}

// No changes needed for the main wrapper function.
void print_ast(t_ast_node *root)
{
    if (!root)
    {
        printf("AST is empty.\n");
        return;
    }
    printf("--- Abstract Syntax Tree ---\n");
    print_ast_recursive(root, 0);
    printf("----------------------------\n");
}
