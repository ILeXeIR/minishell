NAME = minishell

LIBFT = libft.a
LIBFT_DIR = libft
LIBFT_FULL = $(LIBFT_DIR)/$(LIBFT)

LIBS	:= $(LIBFT_FULL) -lreadline

SOURCES =	main.c builtins.c environment.c executor.c \
			general_helpers.c lexer_helper_functions.c lexer.c \
			lexer_word_parsing.c strpart_helpers.c expander.c \
			parser.c parser_helper_functions.c heredoc.c

OBJECTS = $(SOURCES:.c=.o)

CFLAGS += # -Wall -Wextra -Werror

all: $(NAME)

%.o: %.c
	cc $(CFLAGS) -c $< -o $@

$(LIBFT_FULL):
	make -C $(LIBFT_DIR)

$(NAME): $(OBJECTS) $(LIBFT_FULL) $(MLX_FULL)
	cc $(CFLAGS) -o $(NAME) $(OBJECTS) $(LIBS)

clean:
	rm -f $(OBJECTS)
	make clean -C $(LIBFT_DIR)

fclean: clean
	rm -f $(NAME)
	make fclean -C $(LIBFT_DIR)

re: fclean all

.PHONY: all clean fclean re
