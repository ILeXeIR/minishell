/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 13:16:44 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/19 10:02:28 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

#include "../minishell.h"

typedef struct s_lexer t_lexer;
typedef struct s_command t_command;
typedef struct s_buffer t_buffer;
typedef struct s_quotes_part t_quotes_part;

int		lexer(char *line, t_buffer *buffer);
void	try_tokens(char *line, int	*i, t_buffer *buffer);
void	try_word(int *start, char *line, int	*i, t_buffer *buffer);
int     try_quotes_str(char *line, int	*i, t_quotes_part	**str_part_lst, t_buffer *buffer);
int     try_noquotes_str(char *line, int *i, t_quotes_part **str_part_lst, t_buffer *buffer);
void	clear_part_lst(t_quotes_part *str_part_lst);

// lex_lst std functions
t_lexer	**save_lex_ptrs(t_lexer *lexer, t_buffer *buffer);
t_lexer	*lex_lstnew(char *word, int token, t_buffer *buffer);
void	lex_lstadd_back(t_lexer **lst, t_lexer *new);
t_lexer	*lex_lstlast(t_lexer *lst);

// env expansion helpers
int     check_last_lex_node_if_came_from_env(t_buffer *buffer);
int     last_strpart_shifted_for_env_expanded(t_quotes_part	*str_part_lst);

// joining
void	join_strparts_normally(t_quotes_part	*str_part_lst, t_buffer *buffer);
char	*join_strparts_except_last(t_quotes_part *str_part_lst, t_buffer *buffer, int *wild_card_quotes_check);
void    join_latest_str_part_to_last_lex(t_quotes_part *str_part_lst, t_buffer *buffer);
void	post_joining_and_clearing_parts(int *start, char *line, int	*i, t_quotes_part	*str_part_lst, t_buffer *buffer);

// helpers
int     check_non_printable(char *line);
void	scan_part_on_wildcard_quote_check(t_quotes_part	*cur_str_part, int *wild_card_quotes_check);

#endif
