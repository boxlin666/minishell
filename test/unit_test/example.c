#include "testkit.h" // Step 1: Always include the testkit header.

/**
 * The function we want to test.
 * A simple function that adds two integers.
 */
int ft_add(int a, int b)
{
	return (a + b);
}

// --- UNIT TEST DEFINITION ---

/**
 * Here we define a unit test for our ft_add function.
 *
 * UnitTest(test_name) { ... test body ... }
 *
 * - 'test_name' is a unique name for your test case. It should be descriptive.
 * Here, we name it 'ft_add_test_basic'.
 *
 * - The code inside the curly braces is the test itself.
 */
UnitTest(ft_add_test_basic)
{
	// Inside the test, we use tk_assert to check for correctness.
	// tk_assert(condition, "error message format", ...);
	// If the condition is false, the test fails and the message is printed.

	// Test case 1: A simple positive number addition.
	tk_assert(ft_add(5, 10) == 15, "5 + 10 should be 15");

	// Test case 2: Adding a negative number.
	tk_assert(ft_add(5, -3) == 2, "5 + (-3) should be 2");

	// Test case 3: Adding two negative numbers.
	tk_assert(ft_add(-5, -5) == -10, "(-5) + (-5) should be -10");

	// Test case 4: Adding zero.
	tk_assert(ft_add(100, 0) == 100 == 1, "100 + 0 should be 100");
}

/**
 * Let's add another test case to demonstrate a failing test.
 * This test will fail intentionally.
 */
UnitTest(ft_add_test_failing)
{
	// This assertion is incorrect on purpose to show what a failure looks like.
	// The program will not crash; testkit will just report this test as failed.
	tk_assert(ft_add(2, 2) == 5, "This test intentionally fails. 2 + 2 is not 5.");
}