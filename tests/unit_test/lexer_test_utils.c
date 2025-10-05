#include "lexer.h"
#include "libft.h"
#include <stdio.h>
#include <string.h>
#include "testkit.h"
#include "lexer_test.h"

const char *token_type_to_string(t_token_type type) 
{
	switch (type) {
		case UNDEFINED_TOKEN: return "UNDEFINED_TOKEN";
		case WORD: return "WORD";
		case REDIR_IN: return "REDIR_IN";
		case REDIR_OUT: return "REDIR_OUT";
		case REDIR_APPEND: return "REDIR_APPEND";
		case HEREDOC: return "HEREDOC";
		case PIPE: return "PIPE";
		case AND_OP: return "AND_OP";
		case OR_OP: return "OR_OP";
		case LPAREN: return "LPAREN";
		case RPAREN: return "RPAREN";
		case TOKEN_EOF: return "TOKEN_EOF";
		default: return "UNKNOWN";
	}
}

const char *seg_type_to_string(t_seg_type type) {
    switch (type) {
        case LITERAL: return "LITERAL";
        case VAR_EXPANSION: return "VAR_EXPANSION";
        case S_QUOTED_LITERAL: return "S_QUOTED_LITERAL";
        case D_QUOTED_LITERAL: return "D_QUOTED_LITERAL";
        case D_QUOTED_VAR: return "D_QUOTED_VAR";
        default: return "UNKNOWN_SEG_TYPE";
    }
}

t_token	*create_token_struct(char *str, t_token_type type)
{
	t_token	*new_token;

	new_token = malloc(sizeof(t_token));
	if (!new_token)
		return (NULL);
	new_token->content = strdup(str);
	if (!new_token->content)
		return (free(new_token), NULL);
	new_token->type = type;
	new_token->segments = NULL;
	return (new_token);
}

void	add_expected_token(t_list **head, char *str, t_token_type type, t_list *segment_list)
{
	t_token	*token;

	token = create_token_struct(str, type);
	if (token)
	{
		ft_lstadd_back(head, ft_lstnew(token));
		token->segments = segment_list;
	}
}

t_segment *create_segment_struct(char *str, t_seg_type seg_type)
{
	t_segment	*new_segment;

	new_segment = malloc(sizeof(t_segment));
	if (!new_segment)
		return (NULL);
	new_segment->content = strdup(str);
	if (!new_segment->content)
		return (free(new_segment), NULL);
	new_segment->seg_type = seg_type;
	return (new_segment);
}

void	add_expected_segment(t_list **head, char *str, t_seg_type seg_type)
{
	t_segment	*segment;

	segment = create_segment_struct(str, seg_type);
	if (segment)
		ft_lstadd_back(head, ft_lstnew(segment));
}

void	check_token_test(t_list *output_list, t_list *expected_list)
{
	t_token	*output_token;
	t_token *expected_token;

	while (output_list)
	{
		output_token = (t_token *)output_list->content;
		expected_token = (t_token *)expected_list->content;
		tk_assert(strcmp(expected_token->content, output_token->content) == 0,
			"The content of the token node is incorrect. Output %s, Expected %s. \n",
			output_token->content, expected_token->content);
		tk_assert(expected_token->type == output_token->type,
			"The type of the token node is incorrect. Output %s, Expected %s. \n",
			token_type_to_string(output_token->type),
			token_type_to_string(expected_token->type));
		output_list = output_list->next;
		expected_list = expected_list->next;
	}
}

void	check_segment_test(t_list *output_list, t_list *expected_list)
{
	t_token	*output_token;
	t_token *expected_token;
	t_list	*o_seg_list;
	t_list	*e_seg_list;
	t_segment *output_segment;
	t_segment *expected_segment;

	while (output_list)
	{
		output_token = (t_token *)output_list->content;
		expected_token = (t_token *)expected_list->content;
		o_seg_list = output_token->segments;
		e_seg_list = expected_token->segments;
		tk_assert(ft_lstsize(o_seg_list) == ft_lstsize(e_seg_list),
		"The number of segment node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_seg_list), ft_lstsize(e_seg_list));
		while (o_seg_list)
		{
			output_segment = (t_segment *)o_seg_list->content;
			expected_segment = (t_segment *)e_seg_list->content;
			tk_assert(strcmp(expected_segment->content, output_segment->content) == 0,
			"The content of the segment node is incorrect. Output %s, Expected %s. \n",
			output_segment->content, expected_segment->content);
			tk_assert(expected_segment->seg_type == output_segment->seg_type,
			"The type of the segment node is incorrect. Output %s, Expected %s. \n",
			seg_type_to_string(output_segment->seg_type),
			seg_type_to_string(expected_segment->seg_type));
			o_seg_list = o_seg_list->next;
			e_seg_list = e_seg_list->next;
		}
		output_list = output_list->next;
		expected_list = expected_list->next;
	}
}
