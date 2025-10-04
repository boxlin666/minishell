#include "testkit.h"
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

// A helper function to create a file during test setup.
void create_file(const char *path, const char *content) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd != -1) {
        write(fd, content, strlen(content));
        close(fd);
    }
}

// A helper function to clean up files after a test.
void cleanup_file(const char *path) {
    unlink(path);
}

// Setup function for tests that need a file.
void setup_for_redirect_test(void) {
    cleanup_file("output.txt");
    cleanup_file("input.txt");
    create_file("input.txt", "hello from file\n");
}

// Cleanup function for tests that created files.
void cleanup_after_redirect_test(void) {
    cleanup_file("output.txt");
    cleanup_file("input.txt");
}

/*
 * Test Case 1: Test a simple command like "echo hello world".
 * We expect the exit status to be 0 and the output to contain "hello world".
 */
SystemTest(basic_echo, ((const char *[]){"-c", "echo hello world"}), ) {
    // Check if the exit status is 0 (success).
    tk_assert(result->exit_status == 0, "Expected exit status 0, but got %d", result->exit_status);
    // Check if the output string contains "hello world".
    tk_assert(strstr(result->output, "hello world") != NULL, "Output did not contain 'hello world', got: '%s'", result->output);
}

/*
 * Test Case 2: Test the built-in 'exit' command with a specific status code.
 * We run "exit 42" and expect the shell to terminate with exit code 42.
 */
SystemTest(builtin_exit_status, ((const char *[]){"-c", "exit 42"}), ) {
    // The shell's exit status should reflect the argument given to the 'exit' command.
    tk_assert(result->exit_status == 42, "Expected exit status 42 for 'exit 42', but got %d", result->exit_status);
}

SystemTest(builtin_exit_status, ((const char *[]){"-c", "exit 0"}), ) {
    // The shell's exit status should reflect the argument given to the 'exit' command.
    tk_assert(result->exit_status == 0, "Expected exit status 0 for 'exit 0', but got %d", result->exit_status);
}
/*
 * Test Case 3: Test how the shell handles a command that does not exist.
 * The standard behavior is to return an exit status of 127.
 */
SystemTest(command_not_found, ((const char *[]){"-c", "non_exist_command"}), ) {
    // Check for exit status 127, which typically means "command not found".
    tk_assert(result->exit_status == 127, "Expected exit status 127, but got %d", result->exit_status);
    // A good shell should also print an error message to stderr.
    tk_assert(strstr(result->output, "command not found") != NULL, "Expected an error message for a non-existent command");
}

/*
 * Test Case 4: Test a simple pipe.
 * The output of 'echo "pipe test"' should be piped as input to 'wc -c'.
 * 'wc -c' counts the characters. "pipe test\n" is 10 characters.
 */
SystemTest(simple_pipe, ((const char *[]){"-c", "echo \"pipe test\" | wc -c"}), ) {
    tk_assert(result->exit_status == 0, "Expected exit status 0 for a successful pipe, but got %d", result->exit_status);
    // The output should be "10" (with some potential whitespace).
    tk_assert(strstr(result->output, "10") != NULL, "Expected output '10' from 'wc -c', but got '%s'", result->output);
}


/*
 * Test Case 5: Test output redirection (>).
 * This test uses .init and .fini to set up and clean up files.
 */
SystemTest(output_redirection, ((const char *[]){"-c", "echo 'hello redirect' > output.txt"}), .init=setup_for_redirect_test, .fini=cleanup_after_redirect_test) {
    // The command itself should succeed.
    tk_assert(result->exit_status == 0, "Expected exit status 0, but got %d", result->exit_status);

    // The output to the terminal should be empty because it was redirected.
    tk_assert(strcmp(result->output, "") == 0, "Expected empty output, but got '%s'", result->output);

    // Now, we need to read the file 'output.txt' to verify its content.
    int fd = open("output.txt", O_RDONLY);
    tk_assert(fd != -1, "Failed to open redirected output file 'output.txt'");
    
    char buf[100] = {0};
    read(fd, buf, 99);
    close(fd);

    tk_assert(strcmp(buf, "hello redirect\n") == 0, "File content mismatch. Expected 'hello redirect\\n', got '%s'", buf);
}
