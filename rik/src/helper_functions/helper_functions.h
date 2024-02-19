#ifndef HELPER_FUNCTIONS_H
# define HELPER_FUNCTIONS_H

#include "../minishell.h"

typedef struct 	s_lexer         t_lexer;
typedef struct 	s_command       t_command;
typedef struct 	s_quotes_part   t_quotes_part;
typedef struct 	s_buffer    	t_buffer;
typedef enum	e_exit_code		t_exit_code;


t_quotes_part	*strpart_lstnew(char *str, int quote_type);
t_quotes_part	*strpart_lstlast(t_quotes_part *lst);
void            strpart_lstadd_back(t_quotes_part **lst, t_quotes_part *new);

t_lexer	        *lex_lstlast(t_lexer *lst);
void	        lex_lstadd_back(t_lexer **lst, t_lexer *new);
t_lexer	        *lex_lstnew(char *word, int token);
t_lexer			**save_lex_ptrs(t_lexer *lexer);

t_command	    *cmd_lstlast(t_command *lst);
void	        cmd_lstadd_back(t_command **lst, t_command *new);
t_command	    *cmd_lstnew(char **args, int token);
void	        lexnode_to_redir_lst(t_lexer	**redir_cur, t_lexer	**lex_current);

int		        cmd_lex_size(t_lexer	*lex_node);
void	        error_message(int error_type, char *word);
int				lex_size(t_lexer	*lex_node);
void			free_lex_ptrs(t_lexer **lex_ptrs);

void			free_all(t_buffer	*buffer, char	*line);
void			free_cmd_lst(t_command *command_lst);
void			clear_part_lst(t_quotes_part *str_part_lst);

// lexer word parsing
void			try_expander(t_quotes_part **str_part_lst, t_buffer *buffer);
int				try_quotes_str(char *line, int	*i, t_quotes_part	**str_part_lst, t_buffer *buffer);
int				try_noquotes_str(char *line, int	*i, t_quotes_part	**str_part_lst, t_buffer *buffer);
int				strpart_strlen(t_quotes_part *cur_str_part);
char 			*join_strparts(t_quotes_part *str_part_lst);

void			print_error(int code, char *err_msg);
void			init_buffer(t_buffer *buffer);
void			clean_and_exit(t_exit_code code, t_buffer *buffer);

#endif