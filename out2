
OBJDIR = obj/

SRCDIR = src/

LSTDIR = costum_ft_lst/

COLOUR_GREEN=\033[0;32m
COLOUR_END=\033[0m

SRC = $(addprefix $(SRCDIR), main.c \
	lexer.c)

LSTSRC = $(addprefix $(SRCDIR), $(addprefix $(LSTDIR), \
	ft_lstadd_back.c \
	ft_lstnew.c \
	ft_lstlast.c))
# get_path.c
# excecution.c
# parsing.c
# helper_functions.c
OBJ = $(addprefix $(OBJDIR), $(notdir $(SRC:.c=.o)))

LSTOBJS = $(addprefix $(OBJDIR), $(notdir $(LSTSRC:.c=.o)))

NAME = minishell

LINKING = -lreadline

FLAGS = $(LINKING) \
	#-Wall -Werror -Wextra

all: $(OBJDIR) $(NAME)

LIBFTLIB = libft/
LIBFTA = $(LIBFTLIB)libft.a

PIPEXLIB = pipex/
PIPEXA = $(PIPEXLIB)pipex.a

$(OBJDIR):
	mkdir $(OBJDIR)

$(NAME): $(LSTOBJS) $(OBJ)
	make -C $(PIPEXLIB)
	make -C $(LIBFTLIB)
	cc $(OBJ) $(LSTOBJS) $(PIPEXA) $(LIBFTA) $(FLAGS) -o $(NAME)

$(OBJ): $(OBJDIR)%.o: $(SRCDIR)%.c
		cc $(FLAGS) -c $< -o $@

$(LSTOBJS): $(OBJDIR)%.o: $(SRCDIR)$(LSTDIR)%.c
		cc $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(LSTOBJS)
	rm -r $(OBJDIR)

fclean: clean
	rm $(NAME)
	make fclean -C $(PIPEXLIB)
	make fclean -C $(LIBFTLIB)

re:
	make clean
	make
