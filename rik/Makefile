
OBJDIR = obj/

SRCDIR = src/

HELPERDIR = helper_functions/

COLOUR_GREEN=\033[0;32m
COLOUR_END=\033[0m

SRC = $(addprefix $(SRCDIR), main.c \
	lexer.c \
	parser.c)

HELPERSRC = $(addprefix $(SRCDIR), $(addprefix $(HELPERSDIR), \
	lexer_helper_functions.c \
	parser_helper_functions.c))

# get_path.c
# excecution.c
# parsing.c
# helper_functions.c
OBJ = $(addprefix $(OBJDIR), $(notdir $(SRC:.c=.o)))

HELPEROBJS = $(addprefix $(OBJDIR), $(notdir $(HELPERSRC:.c=.o)))

NAME = minishell

LINKING = -lreadline -fsanitize=address

FLAGS = $(LINKING) \
	#-Wall -Werror -Wextra

all: $(OBJDIR) $(NAME)

LIBFTLIB = libft/
LIBFTA = $(LIBFTLIB)libft.a

PIPEXLIB = pipex/
PIPEXA = $(PIPEXLIB)pipex.a

$(OBJDIR):
	mkdir $(OBJDIR)

$(NAME): $(HELPEROBJS) $(OBJ)
	make -C $(PIPEXLIB)
	make -C $(LIBFTLIB)
	cc $(OBJ) $(HELPEROBJS) $(PIPEXA) $(LIBFTA) $(FLAGS) -o $(NAME)

$(OBJ): $(OBJDIR)%.o: $(SRCDIR)%.c
		cc $(FLAGS) -c $< -o $@

$(HELPEROBJS): $(OBJDIR)%.o: $(SRCDIR)$(HELPERDIR)%.c
		cc $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(HELPEROBJS)
	rm -r $(OBJDIR)

fclean: clean
	rm $(NAME)
	make fclean -C $(PIPEXLIB)
	make fclean -C $(LIBFTLIB)

re:
	make clean
	make
