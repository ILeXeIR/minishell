
OBJDIR = obj/
SRCDIR = src/
HELPERDIR = helper_functions/
DEBUGDIR = debug_functions/

COLOUR_GREEN=\033[0;32m
COLOUR_END=\033[0m

SRC = $(addprefix $(SRCDIR), main.c \
	lexer.c \
	parser.c \
	environment.c \
	executor.c \
	expander.c \
	builtins.c \
	heredoc.c \
	wildcard.c \
	expand_env_lexes.c \
	signals.c \
	parser_parenthesis_logic.c \
	parser_parenthesis_logic_p2.c \
	parser_helpers.c)
HELPERSRC = $(addprefix $(SRCDIR), $(addprefix $(HELPERDIR), \
	general_helpers.c \
	lexer_helper_functions.c \
	parser_helper_functions.c \
	lexer_word_parsing.c \
	strpart_helpers.c))
DEBUGSRC = $(addprefix $(SRCDIR), $(addprefix $(DEBUGDIR), \
	debug_functions.c))

OBJ = $(addprefix $(OBJDIR), $(notdir $(SRC:.c=.o)))
HELPEROBJ = $(addprefix $(OBJDIR), $(notdir $(HELPERSRC:.c=.o)))
DEBUGOBJ = $(addprefix $(OBJDIR), $(notdir $(DEBUGSRC:.c=.o)))

NAME = minishell


LINKING = #-fsanitize=address

FLAGS = -g $(LINKING) \
	# -Wall -Werror -Wextra

all: $(OBJDIR) $(NAME)

LIBFTLIB = libft_rik/
LIBFTA = $(LIBFTLIB)libft.a

$(OBJDIR):
	@if test -d $(OBJDIR); then echo $(OBJDIR) exists; \
	else mkdir $(OBJDIR); \
	fi

$(NAME): $(HELPEROBJ) $(DEBUGOBJ) $(d) $(OBJ)
	make -C $(LIBFTLIB)
	cc $(OBJ) $(HELPEROBJ) $(DEBUGOBJ) $(LIBFTA) -lreadline $(FLAGS) -o $(NAME)

$(OBJ): $(OBJDIR)%.o: $(SRCDIR)%.c
		cc $(FLAGS) -c $< -o $@
$(HELPEROBJ): $(OBJDIR)%.o: $(SRCDIR)$(HELPERDIR)%.c
		cc $(FLAGS) -c $< -o $@
$(DEBUGOBJ): $(OBJDIR)%.o: $(SRCDIR)$(DEBUGDIR)%.c
		cc $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(HELPEROBJ) $(DEBUGOBJ)
	if test -d $(OBJDIR); then echo $(OBJDIR) exists; fi


fclean: clean
	make fclean -C $(LIBFTLIB)
	rm $(NAME)

re:
	make clean
	make
