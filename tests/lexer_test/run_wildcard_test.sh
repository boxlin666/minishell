#!/bin/bash

RED="\033[31m"
GREEN="\033[32m"
BLUE="\033[34m"
ORANGE="\033[38;5;208m"
RESET="\033[0m"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TARGET="$SCRIPT_DIR/../../lexer_test"

# 环境变量（你原来的保持不变）
export VAR="var"
export A="a"
export B="b"
export EMPTY_VAR="empty_var"
export SPACE_VAR="space_var"
export _LILOU="lilou"
export SPECIAL='a b c'
export EMPTY=''
touch infile

# 🧩 wildcard 测试环境（在一个独立子目录中）
WILDCARD_DIR="$SCRIPT_DIR/wildcard_env"
mkdir -p "$WILDCARD_DIR"

# 创建测试文件（只用于星号匹配）
(
cd "$WILDCARD_DIR" || exit 1
touch a ab abc a.txt b.txt file file1 file12 file123 note notepad nothing
touch .a .abc .hidden visible
mkdir -p dir1 dir2 dir1/subdir dir2/subdir
touch dir1/a dir1/b dir2/x dir2/y
touch "a file" "file with space" "tab	file" "file*star" "note*pad"
touch FILE File file
for i in {1..5}; do touch many_$i; done
)

# 💡 wildcard 测试列表
WILDCARD_TESTS=(
    # 基础匹配
    "echo *"
    "echo a*"
    "echo *c"
    "echo f*1*"
    "echo *nothing*"
    # dotfiles
    "echo .*"
    "echo a*"
    "echo .*a*"
    # 子目录
    "echo */*"
    "echo dir1/*"
    "echo dir*/b"
    # 含空格文件
    "echo *file*"
    "echo *\ *"
    # 大小写
    "echo f*"
    # 无匹配
    "echo nomatch*"
)

echo -e "\n${BLUE}======= STARTING WILDCARD TESTS =======${RESET}\n"

for i in "${!WILDCARD_TESTS[@]}"; do
    CMD="${WILDCARD_TESTS[i]}"
    LOG_FILE="$SCRIPT_DIR/valgrind-wildcard-test$((i+1)).txt"

    echo -e "${BLUE}=======WILDCARD TEST $((i+1))=======${RESET}"
    echo -e "${ORANGE}Command:${RESET} $CMD"
    
    # 💡 用 bash 自身在 WILDCARD_DIR 下执行，拿到预期结果
    EXPECTED=$(cd "$WILDCARD_DIR" && bash -c "$CMD" 2>/dev/null)
    
    # 💡 调你的 minishell 程序，也在同一个目录下执行
    ACTUAL=$(cd "$WILDCARD_DIR" && valgrind --log-file="$LOG_FILE" "$TARGET" "$CMD" 2>/dev/null)
    
    if grep -q "in use at exit: 0 bytes in 0 blocks" "$LOG_FILE"; then
        echo -e "${GREEN}✅ No memory leaks.${RESET}"
    else
        echo -e "${RED}❌ Memory leaks detected!${RESET}"
    fi

    if grep -q "ERROR SUMMARY: 0 errors from 0 contexts" "$LOG_FILE"; then
        echo -e "${GREEN}✅ No errors.${RESET}"
    else
        echo -e "${RED}❌ Valgrind errors detected.${RESET}"
    fi

    # 去掉末尾空格与换行
    EXPECTED=$(echo "$EXPECTED" | tr -d '\n' | sed 's/[[:space:]]*$//')
    ACTUAL=$(echo "$ACTUAL" | tr -d '\n' | sed 's/[[:space:]]*$//')

    if [ "$EXPECTED" = "$ACTUAL" ]; then
        echo -e "${GREEN}✅ Expansion matches.${RESET}"
        echo -e "${BLUE}Expected:${RESET} $EXPECTED"
        echo -e "${BLUE}Actual:  ${RESET} $ACTUAL"
    else
        echo -e "${RED}❌ Expansion mismatch!${RESET}"
        echo -e "${BLUE}Expected:${RESET} $EXPECTED"
        echo -e "${BLUE}Actual:  ${RESET} $ACTUAL"
    fi

    echo
done

# 🧹 清理
rm -rf "$WILDCARD_DIR"
rm -f infile outfile file

