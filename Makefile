NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude -Ilibft -g
DEPFLAGS=-MMD -MP

MAIN_SRC = minishell.c
SRCS = $(shell find src -name "*.c")
ALL_SRCS = $(SRCS) $(MAIN_SRC)

OBJS_PATH=./objs
OBJS = $(patsubst %.c,$(OBJS_PATH)/%.o,$(ALL_SRCS))
DEPS = $(OBJS:.o=.d)

LIBFT_DIR = libft
LIBFT_A = $(LIBFT_DIR)/libft.a
LIBS = -lreadline -L$(LIBFT_DIR) -lft

UNIT_TEST_NAME = unit_test
UNIT_TEST_SRC = $(shell find test/unit_test -name "*.c") testkit/testkit.c

SYSTEM_TEST_NAME = system_test
SYSTEM_TEST_SRC = $(shell find test/system_test -name "*.c") testkit/testkit.c

LEX_TEST_NAME = lexer_test
LEX_SRCS = $(shell find src -name "*.c") ./tests/lexer_test/lexer_test.c
#LEX_SRCS = $(shell find src/lexer -name "*.c") ./test/lexer_test/lexer_test.c

PARSE_TEST_NAME = parser_test
PARSE_SRCS = $(shell find src/lexer -name "*.c") $(shell find src/parser -name "*.c") ./tests/parser_test/parser_test.c

all: $(NAME)

-include $(DEPS)

$(LIBFT_A):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT_A) $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBS)

$(OBJS_PATH)/%.o:%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS_PATH)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(UNIT_TEST_NAME) $(SYSTEM_TEST_NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean
	@rm -rf ./tests/lexer_test/valgrind*

unit_test: $(LIBFT_A)
	$(CC) $(CFLAGS) -o $(UNIT_TEST_NAME) $(UNIT_TEST_SRC) $(SRCS) $(LIBS)
	@TK_RUN=1 TK_VERBOSE=1 ./$(UNIT_TEST_NAME)
	rm -f ./$(UNIT_TEST_NAME)

system_test: $(LIBFT_A)
	$(CC) $(CFLAGS) -o $(SYSTEM_TEST_NAME) $(SYSTEM_TEST_SRC) $(SRCS) $(LIBS)
	@TK_RUN=1 TK_VERBOSE=1 ./$(SYSTEM_TEST_NAME)

valgrind_lexer_test:
	@echo "=======Running Valgrind on Lexer Test Runner...======="
	@$(CC) $(CFLAGS) -o $(LEX_TEST_NAME) $(LEX_SRCS) $(LIBS)
	@./tests/lexer_test/run_lexer_test.sh
	#rm -f ./$(LEX_TEST_NAME)

valgrind_parser_test:
	@echo "=======Running Valgrind on Lexer Test Runner...======="
	@$(CC) $(CFLAGS) -o $(PARSE_TEST_NAME) $(PARSE_SRCS) $(LIBS)
	@./tests/parser_test/run_parser_test.sh

re: fclean all

.PHONY: all clean fclean re test
