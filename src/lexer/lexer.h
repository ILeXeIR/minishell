/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 13:16:44 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/18 14:54:03 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

#include "../minishell.h"

typedef struct s_lexer t_lexer;
typedef struct s_command t_command;
typedef struct s_buffer t_buffer;

void	try_tokens(char *line, int	*i, t_buffer *buffer);
void	try_word(int *start, char *line, int	*i, t_buffer *buffer);
int		lexer(char *line, t_buffer *buffer);

#endif
