/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/23 08:13:22 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/25 15:47:42 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEBUG_H
# define DEBUG_H

# include "../minishell.h"

typedef struct s_lexer				t_lexer;
typedef struct s_command			t_cmd;
typedef struct s_buffer				t_buffer;
typedef struct s_quotes_part		t_quotes_part;

void	print_cmd_lst(t_cmd	*cmd_lst);
void	print_lex(t_lexer	*lex_lst);
void	print_lex_ptrs(t_lexer **lex_arr);
void	check_cmd_position(t_cmd **cmd_current, t_buffer *buffer);
void	print_strparts(t_quotes_part *cur_strpart);

#endif