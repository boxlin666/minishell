#include "lexer.h"
#include "libft.h"
#include <stdio.h>
#include <string.h>
#include "testkit.h"
#include "lexer_test.h"

//test_case_1: ls        -l
UnitTest(lexer_test_1)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "ls", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "-l", LITERAL);
	e_segment_list3 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "ls", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "-l", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list3);	
	o_token_list = refine_token_list("ls       -l");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case2: echo 'hello world' 'a|b'
UnitTest(lexer_test_2)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "hello world", S_QUOTED_LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "a|b", S_QUOTED_LITERAL);
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "'hello world'", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "'a|b'", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);	
	o_token_list = refine_token_list("echo 'hello world' 'a|b'");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case3: echo "hello world" "a|b"
UnitTest(lexer_test_3)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "hello world", D_QUOTED_LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "a|b", D_QUOTED_LITERAL);
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "\"hello world\"", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "\"a|b\"", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);	
	o_token_list = refine_token_list("echo \"hello world\" \"a|b\"");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case4: echo "$USER" "a$VAR b"
UnitTest(lexer_test_4)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "$USER", D_QUOTED_VAR);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "a$VAR b", D_QUOTED_VAR);
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "\"$USER\"", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "\"a$VAR b\"", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);	
	o_token_list = refine_token_list("echo \"$USER\" \"a$VAR b\"");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case5: echo "" " "
UnitTest(lexer_test_5)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "", D_QUOTED_LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, " ", D_QUOTED_LITERAL);
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "\"\"", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "\" \"", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);	
	o_token_list = refine_token_list("echo \"\" \" \"");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case6: echo ""hello world
UnitTest(lexer_test_6)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "", D_QUOTED_LITERAL);
	add_expected_segment(&e_segment_list2, "hello", LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "world", LITERAL);
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "\"\"hello", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "world", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);	
	o_token_list = refine_token_list("echo \"\"hello world");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case7: echo ''hello""""
UnitTest(lexer_test_7)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "", S_QUOTED_LITERAL);
	add_expected_segment(&e_segment_list2, "hello", LITERAL);
	add_expected_segment(&e_segment_list2, "", D_QUOTED_LITERAL);
	add_expected_segment(&e_segment_list2, "", D_QUOTED_LITERAL);
	e_segment_list3 = NULL;
	
	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "''hello\"\"\"\"", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list3);	
	o_token_list = refine_token_list("echo ''hello\"\"\"\"");

	// Test 1: Number of node:
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case8: cat infile | wc -l
UnitTest(lexer_test_8)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "cat", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "infile", LITERAL);
	e_segment_list3 = NULL;
	e_segment_list4 = NULL;
	add_expected_segment(&e_segment_list4, "wc", LITERAL);
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "-l", LITERAL);
	e_segment_list6 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "cat", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "infile", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "|", PIPE, e_segment_list3);
	add_expected_token(&e_token_list, "wc", WORD, e_segment_list4);
	add_expected_token(&e_token_list, "-l", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list6);
	o_token_list = refine_token_list("cat infile | wc -l");

	// Test 1: Number of node:
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case9: < infile cat | wc -l > outfile
UnitTest(lexer_test_9)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;
	t_list	*e_segment_list7;
	t_list	*e_segment_list8;
	t_list	*e_segment_list9;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "infile", LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "cat", LITERAL);
	e_segment_list4 = NULL;
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "wc", LITERAL);
	e_segment_list6 = NULL;
	add_expected_segment(&e_segment_list6, "-l", LITERAL);
	e_segment_list7 = NULL;
	e_segment_list8 = NULL;
	add_expected_segment(&e_segment_list8, "outfile", LITERAL);
	e_segment_list9 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "<", REDIR_IN, e_segment_list1);
	add_expected_token(&e_token_list, "infile", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "cat", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "|", PIPE, e_segment_list4);
	add_expected_token(&e_token_list, "wc", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "-l", WORD, e_segment_list6);
	add_expected_token(&e_token_list, ">", REDIR_OUT, e_segment_list7);
	add_expected_token(&e_token_list, "outfile", WORD, e_segment_list8);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list9);
	
	o_token_list = refine_token_list("< infile cat | wc -l > outfile");

	// Test 1: Number of node:
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case10: << EOF cat | wc -l >> outfile 
UnitTest(lexer_test_10)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;
	t_list	*e_segment_list7;
	t_list	*e_segment_list8;
	t_list	*e_segment_list9;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "EOF", LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "cat", LITERAL);
	e_segment_list4 = NULL;
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "wc", LITERAL);
	e_segment_list6 = NULL;
	add_expected_segment(&e_segment_list6, "-l", LITERAL);
	e_segment_list7 = NULL;
	e_segment_list8 = NULL;
	add_expected_segment(&e_segment_list8, "outfile", LITERAL);
	e_segment_list9 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "<<", HEREDOC, e_segment_list1);
	add_expected_token(&e_token_list, "EOF", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "cat", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "|", PIPE, e_segment_list4);
	add_expected_token(&e_token_list, "wc", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "-l", WORD, e_segment_list6);
	add_expected_token(&e_token_list, ">>", REDIR_APPEND, e_segment_list7);
	add_expected_token(&e_token_list, "outfile", WORD, e_segment_list8);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list9);
	
	o_token_list = refine_token_list("<< EOF cat | wc -l >> outfile");

	// Test 1: Number of node:
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case11: << EOF cat | grep hello && echo "yes" || echo "no xyz found" 
UnitTest(lexer_test_11)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;
	t_list	*e_segment_list7;
	t_list	*e_segment_list8;
	t_list	*e_segment_list9;
	t_list	*e_segment_list10;
	t_list	*e_segment_list11;
	t_list	*e_segment_list12;
	t_list	*e_segment_list13;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "EOF", LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "cat", LITERAL);
	e_segment_list4 = NULL;
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "grep", LITERAL);
	e_segment_list6 = NULL;
	add_expected_segment(&e_segment_list6, "hello", LITERAL);
	e_segment_list7 = NULL;
	e_segment_list8 = NULL;
	add_expected_segment(&e_segment_list8, "echo", LITERAL);
	e_segment_list9 = NULL;
	add_expected_segment(&e_segment_list9, "yes", D_QUOTED_LITERAL);
	e_segment_list10 = NULL;
	e_segment_list11 = NULL;
	add_expected_segment(&e_segment_list11, "echo", LITERAL);
	e_segment_list12 = NULL;
	add_expected_segment(&e_segment_list12, "no xyz found", D_QUOTED_LITERAL);
	e_segment_list13 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "<<", HEREDOC, e_segment_list1);
	add_expected_token(&e_token_list, "EOF", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "cat", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "|", PIPE, e_segment_list4);
	add_expected_token(&e_token_list, "grep", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "hello", WORD, e_segment_list6);
	add_expected_token(&e_token_list, "&&", AND_OP, e_segment_list7);
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list8);
	add_expected_token(&e_token_list, "\"yes\"", WORD, e_segment_list9);

	add_expected_token(&e_token_list, "||", OR_OP, e_segment_list10);
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list11);
	add_expected_token(&e_token_list, "\"no xyz found\"", WORD, e_segment_list12);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list13);

	o_token_list = refine_token_list("<< EOF cat | grep hello && echo \"yes\" || echo \"no xyz found\"");

	// Test 1: Number of node:
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case12: (echo "hello" | grep hello) && (echo "yes" || echo "no")
UnitTest(lexer_test_12)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;
	t_list	*e_segment_list7;
	t_list	*e_segment_list8;
	t_list	*e_segment_list9;
	t_list	*e_segment_list10;
	t_list	*e_segment_list11;
	t_list	*e_segment_list12;
	t_list	*e_segment_list13;
	t_list	*e_segment_list14;
	t_list	*e_segment_list15;
	t_list	*e_segment_list16;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "echo", LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "hello", D_QUOTED_LITERAL);
	e_segment_list4 = NULL;
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "grep", LITERAL);
	e_segment_list6 = NULL;
	add_expected_segment(&e_segment_list6, "hello", LITERAL);
	e_segment_list7 = NULL;
	e_segment_list8 = NULL;
	e_segment_list9 = NULL;
	e_segment_list10 = NULL;
	add_expected_segment(&e_segment_list10, "echo", LITERAL);
	e_segment_list11 = NULL;
	add_expected_segment(&e_segment_list11, "yes", D_QUOTED_LITERAL);
	e_segment_list12 = NULL;
	e_segment_list13 = NULL;
	add_expected_segment(&e_segment_list13, "echo", LITERAL);
	e_segment_list14 = NULL;
	add_expected_segment(&e_segment_list14, "no", D_QUOTED_LITERAL);
	e_segment_list15 = NULL;
	e_segment_list16 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "(", LPAREN, e_segment_list1);
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "\"hello\"", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "|", PIPE, e_segment_list4);
	add_expected_token(&e_token_list, "grep", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "hello", WORD, e_segment_list6);
	add_expected_token(&e_token_list, ")", RPAREN, e_segment_list7);
	add_expected_token(&e_token_list, "&&", AND_OP, e_segment_list8);
	add_expected_token(&e_token_list, "(", LPAREN, e_segment_list9);
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list10);
	add_expected_token(&e_token_list, "\"yes\"", WORD, e_segment_list11);
	add_expected_token(&e_token_list, "||", OR_OP, e_segment_list12);
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list13);
	add_expected_token(&e_token_list, "\"no\"", WORD, e_segment_list14);
	add_expected_token(&e_token_list, ")", RPAREN, e_segment_list15);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list16);

	o_token_list = refine_token_list("(echo \"hello\" | grep hello) && (echo \"yes\" || echo \"no\")");

	// Test 1: Number of node:
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case13: echo 'a'"b"c
UnitTest(lexer_test_13)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "a", S_QUOTED_LITERAL);
	add_expected_segment(&e_segment_list2, "b", D_QUOTED_LITERAL);
	add_expected_segment(&e_segment_list2, "c", LITERAL);
	e_segment_list3 = NULL;
	
	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "'a'\"b\"c", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list3);	
	o_token_list = refine_token_list("echo 'a'\"b\"c");

	// Test 1: Number of node:
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_14: echo "$PATH" $USER '$SHELL'
UnitTest(lexer_test_14)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "$PATH", D_QUOTED_VAR);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "$USER", VAR_EXPANSION);
	e_segment_list4 = NULL;
	add_expected_segment(&e_segment_list4, "$SHELL", S_QUOTED_LITERAL);
	e_segment_list5 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "\"$PATH\"", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "$USER", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "'$SHELL'", WORD, e_segment_list4);	
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list5);

	o_token_list = refine_token_list("echo \"$PATH\" $USER '$SHELL'");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_15: echo "abc$PATH" 'abc$USER' $"SHELL"
UnitTest(lexer_test_15)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "abc$PATH", D_QUOTED_VAR);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "abc$USER", S_QUOTED_LITERAL);
	e_segment_list4 = NULL;
	add_expected_segment(&e_segment_list4, "$", VAR_EXPANSION);
	add_expected_segment(&e_segment_list4, "SHELL", D_QUOTED_LITERAL);
	e_segment_list5 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "\"abc$PATH\"", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "'abc$USER'", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "$\"SHELL\"", WORD, e_segment_list4);	
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list5);

	o_token_list = refine_token_list("echo \"abc$PATH\" 'abc$USER' $\"SHELL\"");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_16: <empty input cmd line>
UnitTest(lexer_test_16)
{
	t_list	*e_segment_list1;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list1);
	o_token_list = refine_token_list("");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case17: echo '' '  '
UnitTest(lexer_test_17)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "", S_QUOTED_LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "  ", S_QUOTED_LITERAL);
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "''", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "'  '", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);	
	o_token_list = refine_token_list("echo '' '  '");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case18: echo "" '  ' ""''""''
UnitTest(lexer_test_18)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "", D_QUOTED_LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "  ", S_QUOTED_LITERAL);
	e_segment_list4 = NULL;
	add_expected_segment(&e_segment_list4, "", D_QUOTED_LITERAL);
	add_expected_segment(&e_segment_list4, "", S_QUOTED_LITERAL);
	add_expected_segment(&e_segment_list4, "", D_QUOTED_LITERAL);
	add_expected_segment(&e_segment_list4, "", S_QUOTED_LITERAL);
	e_segment_list5 = NULL;


	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "\"\"", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "'  '", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "\"\"''\"\"''", WORD, e_segment_list4);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list5);

	o_token_list = refine_token_list("echo \"\" '  ' \"\"''\"\"''");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_19: echo hello\nworld\tcoucou blabla
UnitTest(lexer_test_19)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "hello", LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "world", LITERAL);
	e_segment_list4 = NULL;
	add_expected_segment(&e_segment_list4, "coucou", LITERAL);
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "blabla", LITERAL);
	e_segment_list6 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "hello", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "world", WORD, e_segment_list3);	
	add_expected_token(&e_token_list, "coucou", WORD, e_segment_list4);
	add_expected_token(&e_token_list, "blabla", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list6);

	o_token_list = refine_token_list("echo hello\nworld\tcoucou blabla");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_20:  <\t input cmd line>
UnitTest(lexer_test_20)
{
	t_list	*e_segment_list1;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list1);
	o_token_list = refine_token_list("   \t     ");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_21: | ls |
UnitTest(lexer_test_21)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "ls", LITERAL);
	e_segment_list3 = NULL;
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "|", PIPE, e_segment_list1);
	add_expected_token(&e_token_list, "ls", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "|", PIPE, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);

	o_token_list = refine_token_list(" | ls | ");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_22: echo>file
UnitTest(lexer_test_22)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "file", LITERAL);
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, ">", REDIR_OUT, e_segment_list2);
	add_expected_token(&e_token_list, "file", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);

	o_token_list = refine_token_list("echo>file");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_23: <Unclosed quote case> echo  'hello world
UnitTest(lexer_test_23)
{
	t_list	*e_token_list;
	t_list	*o_token_list;

	e_token_list = NULL;

	o_token_list = refine_token_list("echo 'hello world");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_24: <Unclosed quote case> echo  hello world'
UnitTest(lexer_test_24)
{
	t_list	*e_token_list;
	t_list	*o_token_list;

	e_token_list = NULL;

	o_token_list = refine_token_list("echo hello world'");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_25: <Unclosed quote case> echo  "hello world
UnitTest(lexer_test_25)
{
	t_list	*e_token_list;
	t_list	*o_token_list;

	e_token_list = NULL;

	o_token_list = refine_token_list("echo \"hello world");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_26: <Unclosed quote case> echo  hello world"
UnitTest(lexer_test_26)
{
	t_list	*e_token_list;
	t_list	*o_token_list;

	e_token_list = NULL;

	o_token_list = refine_token_list("echo hello world\"");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_27: echo >>>>> file
UnitTest(lexer_test_27)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	e_segment_list3 = NULL;
	e_segment_list4 = NULL;
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "file", LITERAL);
	e_segment_list6 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, ">>", REDIR_APPEND, e_segment_list2);
	add_expected_token(&e_token_list, ">>", REDIR_APPEND, e_segment_list3);
	add_expected_token(&e_token_list, ">", REDIR_OUT, e_segment_list4);

	add_expected_token(&e_token_list, "file", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list6);

	o_token_list = refine_token_list("echo >>>>> file");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_28: echo <<<<< file
UnitTest(lexer_test_28)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	e_segment_list3 = NULL;
	e_segment_list4 = NULL;
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "file", LITERAL);
	e_segment_list6 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "<<", HEREDOC, e_segment_list2);
	add_expected_token(&e_token_list, "<<", HEREDOC, e_segment_list3);
	add_expected_token(&e_token_list, "<", REDIR_IN, e_segment_list4);

	add_expected_token(&e_token_list, "file", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list6);

	o_token_list = refine_token_list("echo <<<<< file");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_29: echo ||||| file
UnitTest(lexer_test_29)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	e_segment_list3 = NULL;
	e_segment_list4 = NULL;
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "file", LITERAL);
	e_segment_list6 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "||", OR_OP, e_segment_list2);
	add_expected_token(&e_token_list, "||", OR_OP, e_segment_list3);
	add_expected_token(&e_token_list, "|", PIPE, e_segment_list4);

	add_expected_token(&e_token_list, "file", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list6);

	o_token_list = refine_token_list("echo ||||| file");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

//test_case_30: echo &&&&& file
UnitTest(lexer_test_30)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;
	t_list	*e_segment_list5;
	t_list	*e_segment_list6;

	t_list	*e_token_list;
	t_list	*o_token_list;

	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	e_segment_list3 = NULL;
	e_segment_list4 = NULL;
	add_expected_segment(&e_segment_list4, "&", LITERAL);
	e_segment_list5 = NULL;
	add_expected_segment(&e_segment_list5, "file", LITERAL);
	e_segment_list6 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "&&", AND_OP, e_segment_list2);
	add_expected_token(&e_token_list, "&&", AND_OP, e_segment_list3);
	add_expected_token(&e_token_list, "&", WORD, e_segment_list4);

	add_expected_token(&e_token_list, "file", WORD, e_segment_list5);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list6);

	o_token_list = refine_token_list("echo &&&&& file");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}

 //test_case31: echo helllllllllllllo world
UnitTest(lexer_test_31)
{
	t_list	*e_segment_list1;
	t_list	*e_segment_list2;
	t_list	*e_segment_list3;
	t_list	*e_segment_list4;

	t_list	*e_token_list;
	t_list	*o_token_list;
	
	e_segment_list1 = NULL;
	add_expected_segment(&e_segment_list1, "echo", LITERAL);
	e_segment_list2 = NULL;
	add_expected_segment(&e_segment_list2, "helllllllllllllo", LITERAL);
	e_segment_list3 = NULL;
	add_expected_segment(&e_segment_list3, "world", LITERAL);
	e_segment_list4 = NULL;

	e_token_list = NULL;
	add_expected_token(&e_token_list, "echo", WORD, e_segment_list1);
	add_expected_token(&e_token_list, "helllllllllllllo", WORD, e_segment_list2);
	add_expected_token(&e_token_list, "world", WORD, e_segment_list3);
	add_expected_token(&e_token_list, "", TOKEN_EOF, e_segment_list4);	
	o_token_list = refine_token_list("echo helllllllllllllo world");

	// Test 1: Number of node: 
	tk_assert(ft_lstsize(o_token_list) == ft_lstsize(e_token_list),
		"The number of token node is incorrect. Output %d, Expected %d.\n", 
		ft_lstsize(o_token_list), ft_lstsize(e_token_list));

	// Test 2: String content + token type value.
	check_token_test(o_token_list, e_token_list);
	
	// Test 3: Number of segment node + segment content 
	check_segment_test(o_token_list, e_token_list);

	ft_lstclear(&e_token_list, delete_token);
	ft_lstclear(&o_token_list, delete_token);
}
