/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 20:09:39 by helin             #+#    #+#             */
/*   Updated: 2025/10/03 13:13:05 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "minishell.h"
#include "xwarp.h"

static t_ast_node *parse_pipeline(t_list **tokens);
static t_ast_node *parse_and_or(t_list **tokens);

void    delete_redirection(void *content)
{
    t_redir *redir;

    redir = (t_redir *)content;
    if (!redir)
        return;
    if (redir->filename)
        free(redir->filename);
    free(redir);
}

void	free_list_nodes_only(t_list **lst)
{
    t_list  *cur;
	t_list	*tmp;

	if (!lst || !*lst)
		return ;
    cur = *lst;
	while (cur)
	{
        tmp = cur->next;
        free(cur);
        cur = tmp;
	}
	*lst = NULL;
}

void    free_simple_cmd(t_simple_cmd *cmd_node)
{
    int i;

    i = 0;
    while (cmd_node->argv[i])
    {
        free(cmd_node->argv[i]);
        i++;
    }
    free(cmd_node->argv);
    ft_lstclear(&cmd_node->redirs, delete_redirection);
    free(cmd_node);
}

void    free_ast(t_ast_node *root)
{
    if (!root)
        return ;
    if (root->type == NODE_CMD)
    {
        free_simple_cmd(root->data.cmd_node);
    }
    else
    {
        free_ast(root->data.binary_op.left);
        free_ast(root->data.binary_op.right);
    }
    free(root);
}


static t_token_type peek_token_type(t_list *tokens)
{
    if (!tokens)
        return (TOKEN_EOF);
    return (((t_token *)tokens->content)->type);
}

static  void    *parser_error(t_list *tokens)
{
    t_token *token_struct;
 
    ft_fprintf(2, "minishell: syntax error near unexpected token '");
    if (!tokens || peek_token_type(tokens) == TOKEN_EOF) 
        ft_fprintf(2, "newline");
    else
    {
        token_struct = (t_token *)(tokens->content);
        ft_fprintf(2, "%s", token_struct->result);
    }
    ft_fprintf(2, "'\n");
    return (NULL);
}

static void consume_token(t_list **tokens)
{
    if (tokens && *tokens)
    {
        *tokens = (*tokens)->next;
    }
}

static t_ast_node *create_binary_op_node(t_node_type type, t_ast_node *left, t_ast_node *right)
{
    t_ast_node *node;

    node = xmalloc(sizeof(t_ast_node));
    node->type = type;
    node->data.binary_op.left = left;
    node->data.binary_op.right = right;
    return (node);
}

// Converts the t_list to a NULL-terminated char**.
static char **convert_list_to_argv(t_list *argv_list)
{
    char    **argv;
    t_list  *current;
    int     size;
    int     i;

    size = ft_lstsize(argv_list);
    // Allocate memory for the array of pointers + 1 for the NULL terminator.
    argv = (char **)malloc(sizeof(char *) * (size + 1));
    if (!argv)
        return (NULL); // Malloc error
    
    current = argv_list;
    i = 0;
    while (i < size)
    {
        // For each element, duplicate the string content.
        // It's safer to duplicate in case the token list is freed later.
        argv[i] = ft_strdup((char *)current->content);
        if (!argv[i])
        {
            // Malloc error during strdup, need to free previously allocated strings.
            while (i > 0)
                free(argv[--i]);
            free(argv);
            return (NULL);
        }
        current = current->next;
        i++;
    }
    // The last element of argv MUST be NULL for execve.
    argv[i] = NULL;
    return (argv);
}

static bool is_redirection(t_token_type type)
{
    return (type == REDIR_IN || type == REDIR_OUT || type == REDIR_APPEND || type == HEREDOC);
}
/*
** =============================================================================
** The corrected parse_simple_command function
** =============================================================================
*/
static t_redir_type convert_token_type_to_redir_type(t_token_type type)
{
    if (type == REDIR_IN)
        return (REDIR_INPUT);
    else if (type == REDIR_OUT)
        return (REDIR_OUTPUT);
    else if (type == REDIR_APPEND)
        return (_REDIR_APPEND);
    else if (type == HEREDOC)
        return (REDIR_HEREDOC);
    return (REDIR_NONE); // Should not happen
}

int is_ambiguous_redirect(t_list *token)
{
    t_token *token_struct;
    t_list  *seg_list;
    t_segment   *seg_struct;

    token_struct = (t_token *)token->content;
    if (token_struct->type != WORD)
        return (0);
    seg_list = (t_list *)token_struct->segments;
    seg_struct = (t_segment *)seg_list->content;
    if (ft_lstsize(seg_list) == 1 && seg_struct->seg_type == VAR_EXPANSION && ft_strlen(token_struct->result) == 0)
        return (1);
    return (0);
}

void    print_ambiguous_redirect(t_list *token)
{ 
    t_token *token_struct;
    t_list  *seg_list;
    t_segment   *seg_struct;

    token_struct = (t_token *)token->content;
    seg_list = (t_list *)token_struct->segments;
    seg_struct = (t_segment *)seg_list->content;
    ft_fprintf(2, "minishell: %s ambiguous redirect\n", seg_struct->content);
}

static t_ast_node *parse_simple_command(t_list **tokens)
{
    t_simple_cmd *cmd;
    t_ast_node   *node;
    t_list       *argv_list; // Temporary list to build argv

    cmd = (t_simple_cmd *)ft_calloc(1, sizeof(t_simple_cmd));
    if (!cmd)
        return (NULL);
    argv_list = NULL;
    while (*tokens && peek_token_type(*tokens) != PIPE &&
           peek_token_type(*tokens) != AND_OP && peek_token_type(*tokens) != OR_OP &&
           peek_token_type(*tokens) != LPAREN && peek_token_type(*tokens) != RPAREN)
    {
        // Here we handle WORDs. In a full shell, you'd also handle redirections.
        if (peek_token_type(*tokens) == WORD)
        {
            // THE FIX: Add the token's string content to our temporary list.
            // We assume the token's content is a char*.
            char *content = ((t_token *)(*tokens)->content)->result;
            ft_lstadd_back(&argv_list, ft_lstnew(content));
        }
        else if (is_redirection(peek_token_type(*tokens)))
        {
            t_token_type redir_type = peek_token_type(*tokens);
            consume_token(tokens); // Consume the redirection token
            if (is_ambiguous_redirect(*tokens))
            {
                ft_lstclear(&cmd->redirs, delete_redirection); 
                free(cmd);
                free_list_nodes_only(&argv_list);
                print_ambiguous_redirect(*tokens);
                return (NULL);
            }
            if (!*tokens || peek_token_type(*tokens) != WORD || is_ambiguous_redirect(*tokens))
            { 
                ft_lstclear(&cmd->redirs, delete_redirection); 
                free(cmd);
                free_list_nodes_only(&argv_list);
                // to check memory leak
                //return (NULL);
                return (parser_error(*tokens));
            }
            // to check malloc error
            t_redir *redir = (t_redir *)malloc(sizeof(t_redir));
            if (!redir)
            {
                free(cmd); 
                free_list_nodes_only(&argv_list); 
                return (NULL);
            }
            redir->type = convert_token_type_to_redir_type(redir_type);
            redir->filename = ft_strdup(((t_token *)(*tokens)->content)->result);
            redir->heredoc_fd = -1; // Will be set during execution if
            redir->to_expand = false; // Simplification for now
            ft_lstadd_back(&cmd->redirs, ft_lstnew(redir));
        }
        consume_token(tokens);
    }
    if (!argv_list)
        return (NULL);
    // THE FIX: After the loop, convert the temporary list to the final argv array.
    if (argv_list)
    {
        cmd->argv = convert_list_to_argv(argv_list);
        free_list_nodes_only(&argv_list);
    }
    node = (t_ast_node *)malloc(sizeof(t_ast_node));
    if (!node)
        return (NULL); // You should free 'cmd' here as well in a real project
    node->type = NODE_CMD;
    node->data.cmd_node = cmd;
    return (node);
}

/**
 * @brief Parses the highest precedence units: a grouped command or a simple command.
 * Parentheses are now treated purely for precedence grouping.
 * @param tokens A pointer to the current position in the token list.
 * @return An AST node representing the parsed unit.
 */
static t_ast_node *parse_unit(t_list **tokens)
{
    t_ast_node *sub_ast;// Will hold the AST parsed inside the parentheses.
    t_token_type    next_token_type;

    if (peek_token_type(*tokens) == LPAREN)
    {
        // Consume the opening parenthesis '('.
        consume_token(tokens);
        next_token_type = peek_token_type(*tokens);
        if (next_token_type != LPAREN) 
        {
            if (next_token_type != WORD)
            {
                return (parser_error(*tokens));
            }
        }
        // Recursively call the top-level parser for the content inside.
        sub_ast = parse_and_or(tokens);
        if (!sub_ast)
            return (NULL); // Propagate syntax error.

        // Expect and consume the closing parenthesis ')'.
        if (peek_token_type(*tokens) != RPAREN)
        { 
            free_ast(sub_ast);
            return (parser_error(*tokens));
        }
        consume_token(tokens);

        // THE KEY CHANGE: Simply return the sub-AST directly.
        // Do NOT wrap it in a special node. The parentheses have served
        // their purpose of structuring the tree, and now they disappear.
        return (sub_ast);
    }
    else
    {
        // If not a grouped command, it must be a simple command.
        return (parse_simple_command(tokens));
    }
}

/**
 * @brief Parses a pipeline (a series of commands connected by '|').
 * Pipe has a higher precedence than AND/OR.
 * @param tokens A pointer to the current position in the token list.
 * @return An AST node representing the entire pipeline.
 */
static t_ast_node *parse_pipeline(t_list **tokens)
{
    t_ast_node *left_node;
    t_ast_node *right_node;

    // First, parse the leftmost unit (a command or subshell).
    left_node = parse_unit(tokens);
    if (!left_node)
        return (NULL);
    // After parsing one unit, check if it's followed by a pipe.
    while (peek_token_type(*tokens) == PIPE)
    {
        // Consume the '|' token.
        consume_token(tokens);
        t_token_type next_type = peek_token_type(*tokens);
        if (next_type == PIPE || next_type == AND_OP || next_type == OR_OP || next_type == RPAREN || next_type == TOKEN_EOF || next_type == REDIR_IN || next_type == REDIR_OUT || next_type == REDIR_APPEND || next_type == HEREDOC)
        {
            free_ast(left_node);
            return (parser_error(*tokens)); // Report the error and stop.
        }
        // Parse the right-hand side of the pipe.
        right_node = parse_unit(tokens);
        if (!right_node)
        {
            free_ast(left_node);
            return (NULL);
        }
        // Create a new PIPE node, making the existing tree the left child.
        left_node = create_binary_op_node(NODE_PIPE, left_node, right_node);
    }
    return (left_node);
}

/**
 * @brief Parses AND (&&) and OR (||) operators.
 * This is the entry point for parsing, as these have the lowest precedence.
 * @param tokens A pointer to the current position in the token list.
 * @return The root of the fully constructed AST.
 */
static t_ast_node *parse_and_or(t_list **tokens)
{
    t_ast_node  *left_node;
    t_ast_node  *right_node;
    t_node_type node_type;

    // First, parse the leftmost pipeline.
    left_node = parse_pipeline(tokens);
    if (!left_node)
    {
        return (NULL);
    }
    while (peek_token_type(*tokens) == AND_OP || peek_token_type(*tokens) == OR_OP)
    {
        if (peek_token_type(*tokens) == AND_OP)
            node_type = NODE_AND;
        else
            node_type = NODE_OR;

        consume_token(tokens);
        t_token_type next_type = peek_token_type(*tokens);
        if (next_type == PIPE || next_type == AND_OP || next_type == OR_OP || next_type == RPAREN || next_type == TOKEN_EOF)
        {
            free_ast(left_node);
            return (parser_error(*tokens)); // Report the error and stop.
        }
        // Parse the right-hand side, which is another pipeline.
        right_node = parse_pipeline(tokens);
        if (!right_node)
        {
            free_ast(left_node);
            return (NULL);
        }
        // Create a new AND/OR node, making the existing tree the left child.
        left_node = create_binary_op_node(node_type, left_node, right_node);
    }
    return (left_node);
}

/**
 * @brief The main entry point to build the AST from a token list.
 * @param tokens The head of the linked list of tokens.
 * @return The root node of the generated AST. Returns NULL on failure.
 */
t_ast_node *build_ast(t_list *tokens)
{
    t_list *current;
    t_ast_node *root;
    t_token_type    first_token_type;

    current = tokens;
    if (!current || peek_token_type(current) == TOKEN_EOF)
        return (NULL);
    first_token_type = peek_token_type(current);
    if (first_token_type == PIPE || first_token_type == AND_OP || first_token_type == OR_OP || first_token_type == RPAREN)
        return (parser_error(current));
    root = parse_and_or(&current);
    //print_ast(root);
    if (!root)
       return (NULL);
    // After parsing, we should be at the end of the token list.
    // If not, there's a syntax error (e.g., an unexpected token).
    if (peek_token_type(current) != TOKEN_EOF)
    {
        free_ast(root);
        return (parser_error(current)); 
    }
    return (root);
}
