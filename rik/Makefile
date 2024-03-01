
OBJDIR = obj/
SRCDIR = src/
HELPERDIR = helper_functions/
DEBUGDIR = debug_functions/
HEREDOCDIR = heredoc/

COLOUR_GREEN=\033[0;32m
COLOUR_END=\033[0m

SRC = $(addprefix $(SRCDIR), main.c \
	lexer.c \
	parser.c \
	get_path.c \
	environment.c \
	executor.c \
	builtins.c)
HELPERSRC = $(addprefix $(SRCDIR), $(addprefix $(HELPERDIR), \
	lexer_helper_functions.c \
	general_helpers.c \
	parser_helper_functions.c \
	strpart_helpers.c \
	lexer_word_parsing.c \
	clean_up.c \
	expander.c))
DEBUGSRC = $(addprefix $(SRCDIR), $(addprefix $(DEBUGDIR), \
	debug_functions.c))
HEREDOCSRC = $(addprefix $(SRCDIR), $(addprefix $(HEREDOCDIR), \
	gnl_minishell_utils.c \
	gnl_minishell.c \
	heredoc.c))

OBJ = $(addprefix $(OBJDIR), $(notdir $(SRC:.c=.o)))
HELPEROBJ = $(addprefix $(OBJDIR), $(notdir $(HELPERSRC:.c=.o)))
DEBUGOBJ = $(addprefix $(OBJDIR), $(notdir $(DEBUGSRC:.c=.o)))
HEREDOCOBJ = $(addprefix $(OBJDIR), $(notdir $(HEREDOCSRC:.c=.o)))

NAME = minishell

LINKING = #-fsanitize=address

FLAGS = $(LINKING) \
	# -Wall -Werror -Wextra

all: $(OBJDIR) $(NAME)

LIBFTLIB = libft/
LIBFTA = $(LIBFTLIB)libft.a

PIPEXLIB = pipex/
PIPEXA = $(PIPEXLIB)pipex.a

$(OBJDIR):
	@if test -d $(OBJDIR); then echo $(OBJDIR) exists; \
	else mkdir $(OBJDIR); \
	fi

$(NAME): $(HELPEROBJ) $(DEBUGOBJ) $(HEREDOCOBJ) $(d) $(OBJ)
	make -C $(LIBFTLIB)
	cc $(OBJ) $(HELPEROBJ) $(HEREDOCOBJ) $(DEBUGOBJ) $(LIBFTA) -lreadline $(FLAGS) -o $(NAME)
# make -C $(PIPEXLIB)

$(OBJ): $(OBJDIR)%.o: $(SRCDIR)%.c
		cc $(FLAGS) -c $< -o $@
$(HELPEROBJ): $(OBJDIR)%.o: $(SRCDIR)$(HELPERDIR)%.c
		cc $(FLAGS) -c $< -o $@
$(DEBUGOBJ): $(OBJDIR)%.o: $(SRCDIR)$(DEBUGDIR)%.c
		cc $(FLAGS) -c $< -o $@
$(HEREDOCOBJ): $(OBJDIR)%.o: $(SRCDIR)$(HEREDOCDIR)%.c
		cc $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(HELPEROBJ) $(DEBUGOBJ) $(HEREDOCOBJ)
	if test -d $(OBJDIR); then echo $(OBJDIR) exists; fi


fclean: clean
	make fclean -C $(LIBFTLIB)
	make fclean -C $(PIPEXLIB)
	rm $(NAME)

re:
	make clean
	make
