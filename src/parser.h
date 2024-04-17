
#ifndef PARSER_H
# define PARSER_H

#include "minishell.h"

typedef struct s_lexer t_lexer;
typedef struct s_command t_command;
typedef struct s_buffer t_buffer;

// try tokens in parser
int	    try_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer);
int	    try_pipe_or_logic_token(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer);

// parser helpers
void	(*find_builtin(t_lexer *try_arg))();
int      move_in_out_nodes2(t_lexer	**redir_lst, t_lexer	**lex_current, t_buffer *buffer);

// parenthesis logic
int             check_if_operator(t_lexer	**lex_current);

int             check_parenthesis_after_word(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer);
int	            try_beginning_group(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer);
int	            try_ending_group(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer);
int	            decrement_all_cmd_cnts(t_buffer *buffer);
void             increment_all_open_groups_cnt(t_buffer *buffer);
void	        increase_lenght_previous_groups(t_buffer *buffer);
void	        update_cmd_array(t_buffer *buffer, t_command	*current_cmd);
void	        try_add_cmd_to_ptr_array(t_command	*current_cmd, t_buffer *buffer);
int	            check_group_cnts(t_buffer *buffer, t_lexer **lex_current);
int	            t_cmd_ptrs_len(t_command	**ptr_arr);
void	        init_cmd_group_logic(t_buffer *buffer);
void	        init_cmd_array(int	len, t_buffer *buffer);

// debug
int             print_cmd_group_array(t_buffer *buffer);


#endif