#ifndef LEXER_TEST_H
# define LEXER_TEST_H

const char *token_type_to_string(t_token_type type);
const char *seg_type_to_string(t_seg_type type);
t_token	*create_token_struct(char *str, t_token_type type);
void	add_expected_token(t_list **head, char *str, t_token_type type, t_list *segment_list);
t_segment *create_segment_struct(char *str, t_seg_type seg_type);
void	add_expected_segment(t_list **head, char *str, t_seg_type seg_type);
void	check_token_test(t_list *output_list, t_list *expected_list);
void	check_segment_test(t_list *output_list, t_list *expected_list);

#endif