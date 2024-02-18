#ifndef HELPER_FUNCTIONS_H
# define HELPER_FUNCTIONS_H

#include "../minishell.h"

typedef struct s_lexer          t_lexer;
typedef struct s_command        t_command;
typedef struct s_quotes_part    t_quotes_part;

t_quotes_part	*strpart_lstnew(char *str, int quote_type);
t_quotes_part	*strpart_lstlast(t_quotes_part *lst);
void            strpart_lstadd_back(t_quotes_part **lst, t_quotes_part *new);

t_lexer	        *lex_lstlast(t_lexer *lst);
void	        lex_lstadd_back(t_lexer **lst, t_lexer *new);
t_lexer	        *lex_lstnew(char *word, int token);

t_command	    *cmd_lstlast(t_command *lst);
void	        cmd_lstadd_back(t_command **lst, t_command *new);
t_command	    *cmd_lstnew(char **args, int token);
void	        lexnode_to_redir_lst(t_lexer	**redir_cur, t_lexer	**lex_current);

int		        cmd_lex_size(t_lexer	*lex_node);
void	        error_message(int error_type, char *word);
int				lex_size(t_lexer	*lex_node);
void			free_lex_ptrs(t_lexer **lex_ptrs);

#endif