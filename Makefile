
OBJDIR = obj/
SRCDIR = src/
HELPERDIR = helper_functions/
DEBUGDIR = debug_functions/
ENV_DIR = environment/
BUILTINS_DIR = builtins/
EXECUTOR_DIR = executor/
LEXER_DIR = lexer/

COLOUR_GREEN=\033[0;32m
COLOUR_END=\033[0m

SRC = $(addprefix $(SRCDIR), main.c \
	cleaner.c \
	lexer.c \
	parser.c \
	expander.c \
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
ENV_SRC = $(addprefix $(SRCDIR), $(addprefix $(ENV_DIR), \
	env_create_and_change.c \
	env_delete_and_free.c \
	env_get.c \
	init_environment.c \
	shlvl.c))
BUILTINS_SRC = $(addprefix $(SRCDIR), $(addprefix $(BUILTINS_DIR), \
	b_cd.c \
	b_export.c \
	builtins_others.c \
	builtins_utils.c))
EXECUTOR_SRC = $(addprefix $(SRCDIR), $(addprefix $(EXECUTOR_DIR), \
	command_execute.c \
	command_prepare.c \
	executor_main.c \
	executor_utils.c \
	heredoc.c \
	input_output.c))
LEXER_SRC = $(addprefix $(SRCDIR), $(addprefix $(LEXER_DIR), \
	lexer_main.c \
	try_tokens.c \
	try_word.c))

OBJ = $(addprefix $(OBJDIR), $(notdir $(SRC:.c=.o)))
HELPEROBJ = $(addprefix $(OBJDIR), $(notdir $(HELPERSRC:.c=.o)))
DEBUGOBJ = $(addprefix $(OBJDIR), $(notdir $(DEBUGSRC:.c=.o)))
ENV_OBJ = $(addprefix $(OBJDIR), $(notdir $(ENV_SRC:.c=.o)))
BUILTINS_OBJ = $(addprefix $(OBJDIR), $(notdir $(BUILTINS_SRC:.c=.o)))
EXECUTOR_OBJ = $(addprefix $(OBJDIR), $(notdir $(EXECUTOR_SRC:.c=.o)))
LEXER_OBJ = $(addprefix $(OBJDIR), $(notdir $(LEXER_SRC:.c=.o)))

NAME = minishell


# INCLUDES = -I./src/lexer/lexer.h
LINKING = #-fsanitize=address

FLAGS = -g $(LINKING) \
	# -Wall -Werror -Wextra

all: $(OBJDIR) $(NAME)

LIBFTLIB = libft/
LIBFTA = $(LIBFTLIB)libft.a

$(OBJDIR):
	@if test -d $(OBJDIR); then echo $(OBJDIR) exists; \
		else mkdir $(OBJDIR); \
		fi

$(NAME): $(OBJ) $(HELPEROBJ) $(DEBUGOBJ) $(ENV_OBJ) $(BUILTINS_OBJ) $(EXECUTOR_OBJ) $(LEXER_OBJ)
	make -C $(LIBFTLIB)
	cc $(OBJ) $(HELPEROBJ) $(DEBUGOBJ) $(ENV_OBJ) $(BUILTINS_OBJ) $(EXECUTOR_OBJ) $(LEXER_OBJ)\
		$(LIBFTA) -lreadline $(FLAGS) -o $(NAME)

$(OBJ): $(OBJDIR)%.o: $(SRCDIR)%.c
		cc $(FLAGS) -c  $(INCLUDES) $< -o $@
$(HELPEROBJ): $(OBJDIR)%.o: $(SRCDIR)$(HELPERDIR)%.c
		cc $(FLAGS) -c  $(INCLUDES) $< -o $@
$(DEBUGOBJ): $(OBJDIR)%.o: $(SRCDIR)$(DEBUGDIR)%.c
		cc $(FLAGS) -c  $(INCLUDES) $< -o $@
$(ENV_OBJ): $(OBJDIR)%.o: $(SRCDIR)$(ENV_DIR)%.c
		cc $(FLAGS) -c  $(INCLUDES) $< -o $@
$(BUILTINS_OBJ): $(OBJDIR)%.o: $(SRCDIR)$(BUILTINS_DIR)%.c
		cc $(FLAGS) -c  $(INCLUDES) $< -o $@
$(EXECUTOR_OBJ): $(OBJDIR)%.o: $(SRCDIR)$(EXECUTOR_DIR)%.c
		cc $(FLAGS) -c  $(INCLUDES) $< -o $@
$(LEXER_OBJ): $(OBJDIR)%.o: $(SRCDIR)$(LEXER_DIR)%.c
		cc $(FLAGS) -c  $(INCLUDES) $< -o $@

clean:
	rm -f $(OBJ) $(HELPEROBJ) $(DEBUGOBJ) $(ENV_OBJ) $(BUILTINS_OBJ) $(EXECUTOR_OBJ)
	if test -d $(OBJDIR); then echo $(OBJDIR) exists; fi


fclean: clean
	make fclean -C $(LIBFTLIB)
	rm $(NAME)

re:
	make clean
	make
