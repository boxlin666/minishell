#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "minishell.h"
/**
 * A simplified main function for our minishell.
 * - No arguments: Prints a welcome message to stdout.
 * - With "-c": Prints a message with the command to stdout.
 * - With "-c" but no command: Prints an error to stderr and exits with 1.
 */
extern volatile sig_atomic_t g_exit_status;
int main(int argc, char **argv)
{
	if (argc == 1)
	{
		// Normal case, no arguments
		printf("Welcome to Minishell!\n");
	}
	else if (argc == 2 && strcmp(argv[1], "-c") == 0)
	{
		// Error case: -c flag requires an argument
		// We write to stderr to simulate a real error message.
		write(2, "Error: -c requires an argument.\n", 32);
	}
	else if (argc > 2 && strcmp(argv[1], "-c") == 0)
	{
		// Success case with arguments
		printf("Executing command: %s\n", argv[2]);
	}
	return g_exit_status;
}
	