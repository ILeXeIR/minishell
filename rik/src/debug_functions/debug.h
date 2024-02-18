#ifndef DEBUG_H
# define DEBUG_H

#include "../minishell.h"

typedef struct s_lexer t_lexer;
typedef struct s_command t_command;

void	print_cmd_lst(t_command	*cmd_lst);
void	print_lex(t_lexer	*lex_lst);
void	print_lex_ptrs(t_lexer **lex_arr);

#endif