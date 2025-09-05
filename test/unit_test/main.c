#include <stdio.h>
#include <string.h>
#include <unistd.h> // For write()

/**
 * A simplified main function for our minishell.
 * - No arguments: Prints a welcome message to stdout.
 * - With "-c": Prints a message with the command to stdout.
 * - With "-c" but no command: Prints an error to stderr and exits with 1.
 */
int main(int argc, char **argv)
{
	if (argc == 1)
	{
		// Normal case, no arguments
		printf("Welcome to Minishell!\n");
		return (0);
	}
	else if (argc == 2 && strcmp(argv[1], "-c") == 0)
	{
		// Error case: -c flag requires an argument
		// We write to stderr to simulate a real error message.
		write(2, "Error: -c requires an argument.\n", 32);
		return (1);
	}
	else if (argc > 2 && strcmp(argv[1], "-c") == 0)
	{
		// Success case with arguments
		printf("Executing command: %s\n", argv[2]);
		return (0);
	}
	
	// Default unknown argument case
	write(2, "Error: Unknown arguments.\n", 26);
	return (127);
}