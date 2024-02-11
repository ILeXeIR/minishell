#ifndef DEBUG_H
# define DEBUG_H

#include "../minishell.h"

typedef struct s_lexer t_lexer;
typedef struct s_commands t_commands;

void	print_cmd_lst(t_commands	*cmd_lst);
void	print_lex(t_lexer	*lex_lst);

#endif