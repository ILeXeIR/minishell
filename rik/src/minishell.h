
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

typedef enum e_strpart_type
{
	NOQUOTES = 0,
	SINGLE_QUOTE = '\'',
	DOUBLE_QUOTE = '\"'
}	t_strpart_type;

typedef struct s_quotes_part
{
	t_strpart_type			type;
	char					*part;
	struct s_quotes_part	*next;
	struct s_quotes_part	*sub_part;
}	t_quotes_part;

typedef enum e_bool
{
	FALSE = 0,
	TRUE = 1
}	t_bool;

typedef enum e_token_type
{
	IN = 0,
	HEREDOC = 1,
	PIPE = 2,
	APPEND = 3,
	OUT = 4,
	WORD = 99
}	t_token_type;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_lexer
{
	char			*word;
	t_token_type	token_type;
	struct s_lexer	*next;
}	t_lexer;

typedef struct s_command
{
	t_lexer				*cmd_arg; // command itself and all arguments
	t_lexer				*in_lst; // for < and <<
	t_lexer				*out_lst; // for > and >>
	struct s_command	*next;
}	t_command;

typedef struct s_buffer
{
	t_env		*env_list;
	t_lexer		*lexer_list;
	t_lexer		**lex_ptrs;
	t_command	*cmd_list;
	char		*err_msg;
}	t_buffer;

t_lexer *lexer(char *line, t_buffer *buffer);

void	parser(t_command **command_lst, t_lexer	**lex_current);

// void	ft_lstdelone(t_lexer *lst, void (*del)(void*));
// void	ft_lstclear(t_lexer **lst, void (*del)(void*));
// int		ft_lstsize(t_lexer *lst);
// void	ft_lstiter(t_lexer *lst, void (*f)(void *));
// void	ft_lstadd_back(t_lexer **lst, t_lexer *new);
// void	ft_lstadd_front(t_lexer **lst, t_lexer *new);

#endif
