
OBJDIR = obj/
SRCDIR = src/
HELPERDIR = helper_functions/
DEBUGDIR = debug_functions/
HEREDOCDIR = heredoc/
GNLDIR = gnl/

COLOUR_GREEN=\033[0;32m
COLOUR_END=\033[0m

SRC = $(addprefix $(SRCDIR), main.c \
	lexer.c \
	parser.c \
	environment.c \
	executor.c \
	expander.c \
	builtins.c \
	wildcard.c)
HELPERSRC = $(addprefix $(SRCDIR), $(addprefix $(HELPERDIR), \
	general_helpers.c \
	lexer_helper_functions.c \
	parser_helper_functions.c \
	lexer_word_parsing.c \
	strpart_helpers.c))
DEBUGSRC = $(addprefix $(SRCDIR), $(addprefix $(DEBUGDIR), \
	debug_functions.c))
GNLSRC = $(addprefix $(SRCDIR), $(addprefix $(GNLDIR), \
	get_next_line.c \
	get_next_line_utils.c))
# HEREDOCSRC = $(addprefix $(SRCDIR), $(addprefix $(HEREDOCDIR), \
# 	gnl_minishell_utils.c \
# 	gnl_minishell.c \
# 	heredoc.c))

OBJ = $(addprefix $(OBJDIR), $(notdir $(SRC:.c=.o)))
HELPEROBJ = $(addprefix $(OBJDIR), $(notdir $(HELPERSRC:.c=.o)))
DEBUGOBJ = $(addprefix $(OBJDIR), $(notdir $(DEBUGSRC:.c=.o)))
# HEREDOCOBJ = $(addprefix $(OBJDIR), $(notdir $(HEREDOCSRC:.c=.o)))
GNLOBJ = $(addprefix $(OBJDIR), $(notdir $(GNLSRC:.c=.o)))

NAME = minishell

LINKING = #-fsanitize=address

FLAGS = $(LINKING) \
	# -Wall -Werror -Wextra

all: $(OBJDIR) $(NAME)

LIBFTLIB = libft_rik/
LIBFTA = $(LIBFTLIB)libft.a

$(OBJDIR):
	@if test -d $(OBJDIR); then echo $(OBJDIR) exists; \
	else mkdir $(OBJDIR); \
	fi

$(NAME): $(HELPEROBJ) $(DEBUGOBJ) $(GNLOBJ) $(d) $(OBJ)
	make -C $(LIBFTLIB)
	cc $(OBJ) $(HELPEROBJ) $(GNLOBJ) $(DEBUGOBJ) $(LIBFTA) -lreadline $(FLAGS) -o $(NAME)

$(OBJ): $(OBJDIR)%.o: $(SRCDIR)%.c
		cc $(FLAGS) -c $< -o $@
$(HELPEROBJ): $(OBJDIR)%.o: $(SRCDIR)$(HELPERDIR)%.c
		cc $(FLAGS) -c $< -o $@
$(DEBUGOBJ): $(OBJDIR)%.o: $(SRCDIR)$(DEBUGDIR)%.c
		cc $(FLAGS) -c $< -o $@
# $(HEREDOCOBJ): $(OBJDIR)%.o: $(SRCDIR)$(HEREDOCDIR)%.c
# 		cc $(FLAGS) -c $< -o $@
$(GNLOBJ): $(OBJDIR)%.o: $(SRCDIR)$(GNLDIR)%.c
		cc $(FLAGS) -c $< -o $@
clean:
	rm -f $(OBJ) $(HELPEROBJ) $(GNLOBJ) $(DEBUGOBJ)
	if test -d $(OBJDIR); then echo $(OBJDIR) exists; fi


fclean: clean
	make fclean -C $(LIBFTLIB)
	rm $(NAME)

re:
	make clean
	make
