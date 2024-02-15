
#ifndef MINISHELL_H
# define MINISHELL_H
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include "../libft/libft.h"
#include "helper_functions/helper_functions.h"
#include "debug_functions/debug.h"
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/types.h>
#include <sys/time.h>
#include <stdint.h>

//#include <sys/resource.h>
//#include <sys/wait.h>

#define FALSE 0
#define TRUE 1

#define	WORD 99
#define IN 0
#define HEREDOC 1
#define PIPE 2
#define APPEND 3
#define OUT 4

typedef struct s_lexer
{
	char			*word;
	int		        token_type;
	int				i; //for checking what if it is last direction
	struct s_lexer  *next;
	struct s_lexer  *previous;
	void			**ptr_to_ptr_array;
} t_lexer;

typedef struct s_commands
{
	char 				**arguments;
	int					arg_index;
	int					nbr_of_out_directions;
	t_lexer				*redirections_lst;
	int					pipe_in;
	int					pipe_out;
	struct s_commands	*next;
	struct s_commands	*previous;
} t_commands;

typedef struct s_command_table
{
	char					*infile;
	char					*outfile;
	char					*errfile;
	t_commands				*commands_lst;
	int						nbr_of_commands;
	struct s_command		*static_current_command;//for parsing/building the command
	struct s_simple_command	*static_current_command_table;//for parsing/building
} t_command_table;

t_lexer *lexer(char *line);

void	parser(t_command_table *command_table, t_lexer	*lex_current);

// void	ft_lstdelone(t_lexer *lst, void (*del)(void*));
// void	ft_lstclear(t_lexer **lst, void (*del)(void*));
// int		ft_lstsize(t_lexer *lst);
// void	ft_lstiter(t_lexer *lst, void (*f)(void *));
// void	ft_lstadd_back(t_lexer **lst, t_lexer *new);
// void	ft_lstadd_front(t_lexer **lst, t_lexer *new);

#endif
