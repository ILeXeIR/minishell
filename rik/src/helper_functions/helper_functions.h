#ifndef HELPER_FUNCTIONS_H
# define HELPER_FUNCTIONS_H

#include "../minishell.h"

typedef struct s_lexer t_lexer;
typedef struct s_commands t_commands;

t_lexer	*lex_lstlast(t_lexer *lst);
void	lex_lstadd_back(t_lexer **lst, t_lexer *new);
t_lexer	*lex_lstnew(char *word, int token);

t_commands	*cmd_lstlast(t_commands *lst);
void	cmd_lstadd_back(t_commands **lst, t_commands *new);
t_commands	*cmd_lstnew(char **args, int token);
void	lexnode_to_redir_lst(t_lexer	**redir_cur, t_lexer	**lex_current);

int	cmd_args_size(t_lexer	*lex_node);
void	error_message(int error_type, char *word);

#endif