#!/bin/bash

RED="\033[31m"
GREEN="\033[32m"
BLUE="\033[34m"
RESET="\033[0m"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TARGET="$SCRIPT_DIR/../../lexer_test"

# 测试列表
TESTS=(
    "echo hello world blablabla"
    "echo hello world blablabla2"
    "echo another test case"
)

for i in "${!TESTS[@]}"; do
    LOG_FILE="$SCRIPT_DIR/valgrind-report-test$((i+1)).txt"
    echo -e "${BLUE}=======TEST $((i+1))...=======${RESET}"
    
    valgrind --log-file="$LOG_FILE" "$TARGET" "${TESTS[i]}" >/dev/null

    if grep -q "in use at exit: 0 bytes in 0 blocks" "$LOG_FILE"; then
        echo -e "${GREEN}✅ No memory leaks detected.${RESET}"
    else
        echo -e "${RED}❌ Memory leaks detected! See $LOG_FILE for details.${RESET}"
    fi
done

