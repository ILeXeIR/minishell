
#ifndef MINISHELL_H
# define MINISHELL_H
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include "../libft/libft.h"
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/wait.h>

#define FALSE 0
#define TRUE 1

#define	WORD -1
#define IN 0
#define HEREDOC 1
#define PIPE 2
#define APPEND 3
#define OUT 4

typedef struct s_simple_command
{
        char **arguments;
} t_simple_command;

typedef struct s_command
{
	char *infile;
	char *outfile;
	char *errfile;
	struct s_command		*static_current_command;//for parsing/building the command
	struct s_simple_command	*static_current_simple_command;//for parsing/building
} t_command;

typedef struct s_lexer
{
	char	*word;
	int		        token_type;
	struct s_lexer  *next;
	struct s_lexer  *previous;
} t_lexer;

t_lexer *lexer(char *line);


t_lexer	*ft_lstmap(t_lexer *lst, void *(*f)(void *), void (*del)(void *));
t_lexer	*ft_lstnew(char *word, int token);
t_lexer	*ft_lstlast(t_lexer *lst);
void	ft_lstdelone(t_lexer *lst, void (*del)(void*));
void	ft_lstclear(t_lexer **lst, void (*del)(void*));
int		ft_lstsize(t_lexer *lst);
void	ft_lstiter(t_lexer *lst, void (*f)(void *));
void	ft_lstadd_back(t_lexer **lst, t_lexer *new);
void	ft_lstadd_front(t_lexer **lst, t_lexer *new);

#endif
