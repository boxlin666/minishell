NAME = minishell
CC = cc
CFLAGS = -Iinclude -Ilibft -g -Wall -Wextra -Werror   #-fsanitize=address
DEPFLAGS=-MMD -MP

MAIN_SRC = minishell.c

SRCS = src/builtin/builtin.c \
	   src/builtin/cd.c \
	   src/builtin/echo.c \
	   src/builtin/env.c \
	   src/builtin/exit.c \
	   src/builtin/export.c \
	   src/builtin/pwd.c \
	   src/builtin/unset.c \
	   src/env/env_add.c \
	   src/env/env_list.c \
	   src/env/env_print.c \
	   src/env/env_to_envp.c \
	   src/env/free_env_list.c \
	   src/env/get_env.c \
	   src/env/set_env.c \
	   src/executor/child_routine.c \
	   src/executor/child_routine_utils.c \
	   src/executor/close_all_fds.c \
	   src/executor/execute_group.c \
	   src/executor/execute_logical_op.c \
	   src/executor/execute_node.c \
	   src/executor/execute_pipeline.c \
	   src/executor/execute_simple_command.c \
	   src/executor/execute_utils.c \
	   src/executor/executor.c \
	   src/executor/find_cmd_path.c \
	   src/executor/prepare_heredocs_ast.c \
	   src/executor/prepare_heredoc_utils.c \
	   src/executor/redirection.c \
	   src/lexer/expander_segment.c \
	   src/lexer/expander_utils2.c \
	   src/lexer/expander_utils.c \
	   src/lexer/globbing_check.c \
	   src/lexer/globbing_expand.c \
	   src/lexer/globbing_match.c \
	   src/lexer/globbing_scan.c \
	   src/lexer/globbing_utils.c \
	   src/lexer/lexer.c \
	   src/lexer/lexer_cleanup.c \
	   src/lexer/lexer_expander.c \
	   src/lexer/lexer_refiner.c \
	   src/lexer/lexer_refiner_utils.c \
	   src/lexer/lexer_state.c \
	   src/lexer/lexer_token.c \
	   src/lexer/lexer_utils.c \
	   src/lexer/remove_empty_token.c \
	   src/main/execute_command.c \
	   src/main/loop.c \
	   src/parser/parser_ast_utils.c \
	   src/parser/parser_build_ast.c \
	   src/parser/parser_cleanup.c \
	   src/parser/parser_redirection.c \
	   src/parser/parser_simple_cmd.c \
	   src/parser/parser_simple_cmd_utils.c \
	   src/parser/parser_unit.c \
	   src/signals/handle_signals.c \
	   src/signals/signal_heredoc.c \
	   src/signals/signals.c \
	   src/utils/join_argv.c \
	   src/utils/str_utils.c \
	   src/utils/check_exit_args.c \

ALL_SRCS = $(SRCS) $(MAIN_SRC)

OBJS_PATH=./objs
OBJS = $(patsubst %.c,$(OBJS_PATH)/%.o,$(ALL_SRCS))
DEPS = $(OBJS:.o=.d)

LIBFT_DIR = libft
LIBFT_A = $(LIBFT_DIR)/libft.a
LIBS = -lreadline -L$(LIBFT_DIR) -lft

UNIT_TEST_NAME = unit_test

UNIT_TEST_SRC = tests/unit_test/example.c \
				tests/unit_test/lexer_test.c \
				tests/unit_test/lexer_test_utils.c \
				tests/unit_test/main.c \
				tests/unit_test/system.c \
				testkit/testkit.c

SYSTEM_TEST_NAME = system_test

SYSTEM_TEST_SRC = testkit/testkit.c

LEX_TEST_NAME = lexer_test

LEX_SRCS = $(SRCS) ./tests/lexer_test/lexer_test.c

PARSE_TEST_NAME = parser_test

PARSE_SRCS = $(SRCS) ./tests/parser_test/parser_test.c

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
	@rm -rf ./tests/lexer_test/valgrind*
	@rm -rf ./tests/parser_test/valgrind*

fclean: clean
	rm -f $(NAME) $(UNIT_TEST_NAME) $(LEX_TEST_NAME) $(PARSE_TEST_NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

unit_test: $(LIBFT_A)
	$(CC) $(CFLAGS) -o $(UNIT_TEST_NAME) $(UNIT_TEST_SRC) $(SRCS) $(LIBS)
	@TK_RUN=1 TK_VERBOSE=1 ./$(UNIT_TEST_NAME)
	rm -f ./$(UNIT_TEST_NAME)

valgrind_lexer_test:
	@echo "=======Running Valgrind on Lexer Test Runner...======="
	@$(CC) $(CFLAGS) -o $(LEX_TEST_NAME) $(LEX_SRCS) $(LIBS)
	@./tests/lexer_test/run_lexer_test.sh
	#rm -f ./$(LEX_TEST_NAME)

valgrind_parser_test:
	@echo "=======Running Valgrind on Lexer Test Runner...======="
	@$(CC) $(CFLAGS) -o $(PARSE_TEST_NAME) $(PARSE_SRCS) $(LIBS)
	@./tests/parser_test/run_parser_test.sh
	rm -rf ./$(PARSE_TEST_NAME)


re: fclean all

.PHONY: all clean fclean re test
