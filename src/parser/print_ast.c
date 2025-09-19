/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:27:22 by helin             #+#    #+#             */
/*   Updated: 2025/09/19 20:43:54 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"parser.h"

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
    return ("INVALID");
}

static void print_simple_cmd(t_simple_cmd *cmd, int depth)
{
    int i;

    (void)  depth; // Currently unused, but can be used for indentation if needed.
    if (!cmd)
        return;
    // Print the command and its arguments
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
    // (Optional) You can also loop through cmd->redirects and print them.
    // print_redirects(cmd->redirects, depth + 1);
}

static void print_ast_recursive(t_ast_node *node, int depth)
{
    // Base case: If the node is NULL, we've reached the end of a branch.
    if (!node)
    {
        print_indent(depth);
        printf("<null>\n");
        return;
    }

    // 1. Print the current node's info (Root)
    print_indent(depth);
    printf("NODE: %s", get_node_type_str(node->type));

    // For command nodes, print their argv on the same line.
    if (node->type == NODE_CMD)
    {
        print_simple_cmd(node->data.cmd_node, depth);
        return; // CMD nodes are leaves, no children to recurse on.
    }
    printf("\n"); // Newline for operator nodes

    // 2. Recurse on children (Left and Right, if they exist)
    if (node->type == NODE_PIPE || node->type == NODE_AND || node->type == NODE_OR)
    {
        print_indent(depth);
        printf(" L: \n");
        print_ast_recursive(node->data.binary_op.left, depth + 1);
        print_indent(depth);
        printf(" R: \n");
        print_ast_recursive(node->data.binary_op.right, depth + 1);
    }
}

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
