#include "lexer.h"
#include "libft.h"
#include <stdio.h>
#include <string.h>
#include "testkit.h"
#include "lexer_test.h"

//test_case_1: ls -l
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
	o_token_list = refine_token_list("ls -l");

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