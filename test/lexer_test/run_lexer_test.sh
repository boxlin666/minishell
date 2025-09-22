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
    "<< \"\$PATH\""
    "|||||||"
    'echo $NOT_DEFINED'
    'echo $?'
    'echo $'
    'echo $_'
    'echo $1'
    "echo '\${PATH}'"
    "echo \"abc\$USERdef\"  \"abc\$USER def\" " 
    "echo '\$USER'abc"
    "echo \"\$HOME\$USER\""
    "echo \"\$?\"\$?"
    "echo \$PATH\$PATH"
    "echo \$\$"
    "abc\$\$def"
    "abc\$?def"
    "\$*"
    "prefix\$HOME/suffix"
    "\$A\$B"
    "\$9abc"
    "\$1\$2"
    "end\$"
    "\$_"
    "a\$ b"
    "prefix-\$EMPTY_VAR-suffix"
    "\$SPACE_VAR"
    "\$_LILOU"
    "\$?hello"
    "echo 'abc\$USER'def  \"abc\$USER\"def "
    "\$784"
    "\$ abc"
    "\$!abc"
    "\$UNSET"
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

	if grep -q "ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)" "$LOG_FILE"; then
        	echo -e "${GREEN}✅ No errors detected.${RESET}"
	else
        	echo -e "${RED}❌ Error detected! See $LOG_FILE for details.${RESET}"
    fi
done

