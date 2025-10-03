#!/bin/bash

RED="\033[31m"
GREEN="\033[32m"
BLUE="\033[34m"
ORANGE="\033[38;5;208m"
RESET="\033[0m"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TARGET="$SCRIPT_DIR/../../parser_test"

# test list
TESTS=(
	"|"
    "||"
    "| ls"
    "ls |"
    "ls || ls"
    "<"
    ">"
    ">>"
    "<<"
    "ls >"
    "ls <" 
    "ls >>"
    "ls <<"
    "ls > | ls"
    "ls < > file"
    "cat < infile >"
    "ls >>> file"
    "ls <<< file"
    "ls >< file"
    "echo 'hello"
    "echo \"world"
    "echo \"nested 'quotes"
    "echo 'nested \" quotes"
    "("
    ")"
    "())"
    "((ls))"
    "ls (echo hi)"
    "(ls"
    "ls)"
    "()"
    ")("
    "| > file"
    "ls | | wc"
    "ls < < file"
    "ls < < file"
    "cat <<"
    "cat <<EOF"
    "ls > > file"
    "echo hello &&"
    "ls ; ; ls"
    "ls & ls"
    "ls && echo ok"
    "&& ls"
    "ls &&"
    "(ls && echo ok)"
    "ls || echo fail"
    "|| ls"
    "ls ||"
    "(ls || echo fail)"
    "ls && echo ok || echo fail"
    "(ls && echo ok) || echo fail"
    "(ls) && (echo ok)"
    "(ls || echo fail) && echo hi"
    "(ls) | wc"
    "(ls) > out"
    "(ls && echo ok) | wc"
    "(ls || echo fail) > out"
    "ls < file >"
    "ls >>"
    "| > file"
    "ls | > file"
    "ls | << EOF"
    "echo \"hello\\"
    "echo 'hello\\"
    "((ls && echo ok))"
    "(ls | grep foo) && echo ok"
    "(ls > out) | wc"
    " \"\" "
    " ; "
    "cat <<EOF"
    "echo (hello"
    "echo hello("
    "cat < \$EMPTY"
    "cat | < infile wc"
    "cat | <"
)

for i in "${!TESTS[@]}"; do
    LOG_FILE="$SCRIPT_DIR/valgrind-report-test$((i+1)).txt"
    echo -e "${BLUE}=======TEST $((i+1))...=======${RESET}"
    echo -e "${BLUE}test case:${RESET} ${ORANGE}${TESTS[i]}${RESET}"
    valgrind --log-file="$LOG_FILE" "$TARGET" "${TESTS[i]}"

    if grep -q "in use at exit: 0 bytes in 0 blocks" "$LOG_FILE"; then
        echo -e "${GREEN}✅ No memory leaks detected.${RESET}"
    else
        echo -e "${RED}❌ Memory leaks detected! See $LOG_FILE for details.${RESET}"
    fi

	if grep -q "ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)" "$LOG_FILE"; then
        	echo -e "${GREEN}✅ No errors detected.${RESET}"
	else
        	echo -e "${RED}❌ Error detected! See $LOG_FILE for details.${RESET}"

    # 获取期望结果（bash 自己展开变量）
    fi
   
    EXPECTED=$(eval "echo ${TESTS[i]}")
    # 获取你的程序输出（假设它会输出到 stdout）
    ACTUAL=$("$TARGET" "${TESTS[i]}")

    EXPECTED=$(echo "$EXPECTED" | tr -d '\n' | sed 's/[[:space:]]*$//')
    ACTUAL=$(echo "$ACTUAL" | tr -d '\n' | sed 's/[[:space:]]*$//')

done

rm -f infile
rm -f file
rm -f outfile

