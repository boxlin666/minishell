#!/bin/bash

#==============================================================================#
#                            Minishell Test Script                             #
#                                                                              #
#  This script tests your minishell by comparing its output and exit status    #
#  with the real bash for a series of predefined commands.                     #
#                                                                              #
#  How to use:                                                                 #
#  1. Make sure your minishell executable is compiled.                         #
#  2. Place this script in the same directory as your minishell executable,    #
#     or update the MINISHELL_PATH variable below.                             #
#  3. Make the script executable: `chmod +x test.sh`                           #
#  4. Run the script: `./test.sh`                                              #
#                                                                              #
#==============================================================================#

# --- Configuration ---
# Path to your minishell executable.
MINISHELL_PATH="./minishell"

# Log file to store detailed outputs for failed tests.
LOG_FILE="minishell_test.log"

# --- Colors for Output ---
COLOR_RESET="\033[0m"
COLOR_GREEN="\033[32m"
COLOR_RED="\033[31m"
COLOR_YELLOW="\033[33m"
COLOR_BLUE="\033[34m"

# --- Test Counters ---
tests_passed=0
tests_failed=0

# --- Test Initialization ---
# Clean up log file from previous runs.
rm -f $LOG_FILE
# Check if the minishell executable exists and is executable.
if [ ! -x "$MINISHELL_PATH" ]; then
    echo -e "${COLOR_RED}Error: Minishell executable not found or not executable at '$MINISHELL_PATH'${COLOR_RESET}"
    exit 1
fi
echo -e "${COLOR_BLUE}Starting tests for $MINISHELL_PATH...${COLOR_RESET}\n"


#==============================================================================#
#                                 Test Runner                                  #
#==============================================================================#
# This function runs a single test case.
# It executes a command in both bash and your minishell, then compares:
# 1. Standard Output (stdout)
# 2. Exit Status Code
#
# Arguments:
#   $1 - The command string to test.
#   $2 - A description of the test case.
#==============================================================================#
run_test() {
    local cmd="$1"
    local description="$2"

    # Create temporary files to capture the outputs.
    local minishell_out_file=$(mktemp)
    local bash_out_file=$(mktemp)

    # Execute the command in your minishell and capture stdout and the exit code.
    # We run it in a subshell `()` to prevent `exit` from killing the test script.
    (eval "$MINISHELL_PATH -c \"$cmd\"" > "$minishell_out_file" 2>&1)
    local minishell_status=$?

    # Execute the command in bash and capture stdout and the exit code.
    (eval "bash -c \"$cmd\"" > "$bash_out_file" 2>&1)
    local bash_status=$?

    # Compare the output files and exit codes.
    if diff -q "$minishell_out_file" "$bash_out_file" >/dev/null && [ "$minishell_status" -eq "$bash_status" ]; then
        # Test passed.
        echo -e "[  ${COLOR_GREEN}OK${COLOR_RESET}  ] ${description}"
        ((tests_passed++))
    else
        # Test failed.
        echo -e "[  ${COLOR_RED}KO${COLOR_RESET}  ] ${description}"
        ((tests_failed++))

        # Log the failure details for debugging.
        echo "============================================================" >> "$LOG_FILE"
        echo "FAILED TEST: $description" >> "$LOG_FILE"
        echo "COMMAND: $cmd" >> "$LOG_FILE"
        echo "------------------------------------------------------------" >> "$LOG_FILE"
        echo "--- EXIT CODES ---" >> "$LOG_FILE"
        echo "BASH      : $bash_status" >> "$LOG_FILE"
        echo "MINISHELL : $minishell_status" >> "$LOG_FILE"
        echo "--- OUTPUT DIFF ---" >> "$LOG_FILE"
        diff -u "$bash_out_file" "$minishell_out_file" >> "$LOG_FILE"
        echo "============================================================\n" >> "$LOG_FILE"
    fi

    # Clean up temporary files.
    rm -f "$minishell_out_file" "$bash_out_file"
}

#==============================================================================#
#                                  Test Cases                                  #
#  Add your test cases here. Follow the format:                                #
#  run_test "command_string" "Test description"                                #
#==============================================================================#

echo -e "${COLOR_YELLOW}--- Basic Commands ---${COLOR_RESET}"
run_test "ls" "Simple command: ls"
run_test "echo hello world" "Command with arguments: echo"
run_test "pwd" "Simple built-in: pwd"
run_test "/bin/echo testing absolute path" "Command with absolute path"
run_test "command_that_does_not_exist" "Non-existent command"

echo -e "\n${COLOR_YELLOW}--- Quotes and Expansions ---${COLOR_RESET}"
run_test "echo 'hello   world'" "Single quotes preserve spaces"
run_test "echo \"hello   world\"" "Double quotes preserve spaces"
run_test "echo \"\$USER\"" "Variable expansion in double quotes"
run_test "echo '\$USER'" "No variable expansion in single quotes"
run_test "echo hello\" world\"" "Quotes in the middle of arguments"
run_test "echo" "Echo with no arguments"
run_test "echo -n hello" "Echo with -n flag"

echo -e "\n${COLOR_YELLOW}--- Pipes ---${COLOR_RESET}"
run_test "ls -1 | wc -l" "Simple pipe"
run_test "echo \"one\\ntwo\\nthree\" | grep two" "Pipe with grep"
run_test "cat Makefile | grep SRC | wc -l" "Multiple pipes"

echo -e "\n${COLOR_YELLOW}--- Redirects ---${COLOR_RESET}"
# Create a test file for input redirection.
echo "line one\nline two" > infile.txt
run_test "echo hello > outfile.txt" "Output redirection (create/truncate)"
run_test "cat outfile.txt" "Verify output redirection"
run_test "echo world >> outfile.txt" "Output redirection (append)"
run_test "cat < infile.txt" "Input redirection"
run_test "cat < infile.txt | wc -l" "Input redirection with pipe"
run_test "cat < non_existent_file" "Input redirection with non-existent file"
# Clean up test files.
rm -f infile.txt outfile.txt

echo -e "\n${COLOR_YELLOW}--- Built-ins and Edge Cases ---${COLOR_RESET}"
run_test "cd .." "Built-in: cd"
run_test "export VAR=test && echo \$VAR" "Built-in: export"
run_test "    " "Empty command with only spaces"
run_test "exit 42" "Built-in: exit with status"


#==============================================================================#
#                                Test Summary                                  #
#==============================================================================#
echo -e "\n${COLOR_BLUE}-------------------- SUMMARY --------------------${COLOR_RESET}"
echo -e "Tests Passed: ${COLOR_GREEN}${tests_passed}${COLOR_RESET}"
echo -e "Tests Failed: ${COLOR_RED}${tests_failed}${COLOR_RESET}"
if [ $tests_failed -gt 0 ]; then
    echo -e "\n${COLOR_YELLOW}Check '${LOG_FILE}' for detailed failure reports.${COLOR_RESET}"
fi
echo -e "${COLOR_BLUE}---------------------------------------------------${COLOR_RESET}"

# Return a non-zero exit code if any test failed, useful for CI/CD pipelines.
exit $tests_failed