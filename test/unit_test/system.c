#include "testkit.h" // The testkit header
#include <string.h>  // We need strstr() to search within the output string

/**
 * Declares a system test using the SystemTest macro.
 *
 * SystemTest(name, argv_, ...)
 *
 * - name: The name of the test case.
 * - argv_: An array of strings representing the arguments you want to pass
 * to main(). This simulates argv[1], argv[2], etc.
 * An empty array `{}` means no arguments are passed (argc will be 1).
 */

// Test Case 1: Running the program with no arguments.
SystemTest(no_args_prints_welcome, ((const char *[]){}))
{
	// Inside the test body, testkit provides a 'result' pointer
	// of type 'struct tk_result *'.

	// Check 1: The program should exit with status 0 (success).
	tk_assert(result->exit_status == 0, "Expected exit status 0, but got %d", result->exit_status);

	// Check 2: The combined output (stdout + stderr) should contain the welcome message.
	// We use strstr() to check if a substring exists in the output.
	tk_assert(strstr(result->output, "Welcome to Minishell!") != NULL, "Output should contain the welcome message");
}

// Test Case 2: Testing the error handling for "-c" flag without a command.
SystemTest(c_flag_without_argument_fails, ((const char *[]){"-c"}))
{
	// Check 1: The program should exit with a non-zero status code.
	tk_assert(result->exit_status == 1, "Expected exit status 1 for this error, but got %d", result->exit_status);

	// Check 2: The output should contain the specific error message.
	// Note that testkit captures both stdout and stderr into result->output.
	tk_assert(strstr(result->output, "Error: -c requires an argument.") != NULL, "Output should contain the specific error for -c");
}

// Test Case 3: Testing the success case for "-c" flag with a command.
SystemTest(c_flag_with_command_succeeds, ((const char *[]){"-c", "ls -l"}))
{
	// Check 1: The program should exit successfully.
	tk_assert(result->exit_status == 0, "Expected exit status 0, but got %d", result->exit_status);

	// Check 2: The output should show the command being "executed".
	tk_assert(strstr(result->output, "Executing command: ls -l") != NULL, "Output should confirm command execution");
}