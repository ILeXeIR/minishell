/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/31 10:17:33 by rverhoev          #+#    #+#             */
/*   Updated: 2023/10/31 10:17:36 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEREDOC_H
# define HEREDOC_H
# define GNL_BUF 1 
# define CTRL_C_RETURN -1
# define CTRL_D_RETURN -2

# include "stdlib.h"
# include "stdio.h"
# include "unistd.h"
# include "../../libft_rik/libft.h"

typedef struct 	s_buffer	t_buffer;
typedef struct 	s_lexer		t_lexer;

typedef struct list
{
	char		*buffer;
	struct list	*next;
}	t_list;

void	open_heredoc(t_lexer *lexer_hd, t_buffer *buffer, int i);
char	*gnl_minishell(int fd);

#endif
