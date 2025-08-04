NAME = minishell

CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude

SRCS = $(shell find src -name "*.c") minishell.c
OBJS = $(SRCS:.c=.o)

LIBS = -lreadline

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
