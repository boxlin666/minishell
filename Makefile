NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude -Ilibft -g
DEPFLAGS=-MMD -MP

SRCS = $(shell find src -name "*.c") minishell.c
OBJS_PATH=./objs
OBJS = $(patsubst %.c,$(OBJS_PATH)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

LIBFT_DIR = libft
LIBFT_A = $(LIBFT_DIR)/libft.a
LIBS = -lreadline -L$(LIBFT_DIR) -lft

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
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
