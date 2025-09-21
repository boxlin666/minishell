#!/bin/bash

RED="\033[31m"
GREEN="\033[32m"
BLUE="\033[34m"
RESET="\033[0m"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TARGET="$SCRIPT_DIR/../../lexer_test"

# test list
TESTS=(
    "ls		-l"
    "echo 'hello world' 'a|b'"
    "echo \"hello world\" \"a|b\""
    'echo "$USER" "a$VAR b"'
    "echo \"\" \" \""
    "echo \"\"hello world"
    "echo ''hello\"\"\"\""
    "cat infile | wc -l"
    "< infile cat | wc -l > outfile"
    "<< EOF cat | wc -l >> outfile"
    "<< EOF cat | grep hello && echo \"yes\" || echo \"no xyz found\""
    "(echo \"hello\" | grep hello) && (echo \"yes\" || echo \"no\")"
    "echo 'a'\"b\"c"
    "echo \"\$PATH\" \$USER '\$SHELL'"
    "echo \"abc\$PATH\" 'abc\$USER' $\"SHELL\""
    ""
    "echo '' '  '"
    "echo \"\" '   ' \"\"''\"\"''"
    "echo hello
world	coucou blabla"
    "	"
    "| ls |"
    "echo>file"
    "echo 'hello world"
    "echo hello world'"
    "echo \"hello world"
    "echo hello world\""
    "echo >>>>> file"
    "echo <<<<< file"
    "echo ||||| file"
    "echo &&&&& file"
    "echo helllllllllllllo world"
    "echo \$?hello"
    "<< \$PATH"
)

for i in "${!TESTS[@]}"; do
    LOG_FILE="$SCRIPT_DIR/valgrind-report-test$((i+1)).txt"
    echo -e "${BLUE}=======TEST $((i+1))...=======${RESET}"
    
    valgrind --log-file="$LOG_FILE" "$TARGET" "${TESTS[i]}"

    if grep -q "in use at exit: 0 bytes in 0 blocks" "$LOG_FILE"; then
        echo -e "${GREEN}✅ No memory leaks detected.${RESET}"
    else
        echo -e "${RED}❌ Memory leaks detected! See $LOG_FILE for details.${RESET}"
    fi
done

