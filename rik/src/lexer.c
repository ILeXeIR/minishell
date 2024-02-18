/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:13:48 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/18 12:36:40 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdint.h>

static void	try_word(int *start, char *line, int	*i, t_lexer **lex_lst)
{
	t_quotes_part	*str_part_lst;
	char 			*total_str;

	str_part_lst = NULL;
	while (line[*i] != '\0')
	{
		if (line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE)
			try_quotes_str(line, i, &str_part_lst);
		else
			try_noquotes_str(line, i, &str_part_lst);
		if (ft_strchr(" <>|", line[*i]) != NULL)
			break;
	}
	if (*i > *start)
	{
		total_str = join_strparts(str_part_lst);
		if (!total_str)
			return;
		lex_lstadd_back(lex_lst, lex_lstnew(total_str, WORD));
		clear_part_lst(str_part_lst);
	}
	while (line[*i] == ' ')
		(*i)++;
}

static void	try_tokens(char *line, int	*i, t_lexer **lex_lst)
{
	if (ft_strncmp(&line[*i], "<<", 2) == 0)
	{
		lex_lstadd_back(lex_lst, lex_lstnew(NULL, HEREDOC));
		*i += 2;
	}
	else if (ft_strncmp(&line[*i], ">>", 2) == 0)
	{
		lex_lstadd_back(lex_lst, lex_lstnew(NULL, APPEND));
		*i += 2;
	}
	else if (line[*i] == '<')
	{
		lex_lstadd_back(lex_lst, lex_lstnew(NULL, IN));
		(*i)++;
	}
	else if (line[*i] == '>')
	{
		lex_lstadd_back(lex_lst, lex_lstnew(NULL, OUT));
		(*i)++;
	}
	else if (line[*i] == '|')
	{
		lex_lstadd_back(lex_lst, lex_lstnew(NULL, PIPE));
		(*i)++;
	}
}

/*
	puts either a token or a word into the next node

	handling newlines also needed??
*/
t_lexer *lexer(char *line, t_buffer *buffer)
{
	int		len;
	int		i;
	int		start;
	t_lexer	*lex_lst;

	lex_lst = NULL;
	i = 0;
	len = ft_strlen(line);
	while (i <= len)
	{
		start = i;
		try_word(&start, line, &i, &lex_lst);
		try_tokens(line, &i, &lex_lst);
		if (i == start)
			break;
	}
	buffer->lex_ptrs = save_lex_ptrs(lex_lst);
	return (lex_lst);
}
// printf("i %d, start %d.  %s\n", i, start, &line[i]);
// printf("%s\n", &line[i]);

// what if adjecent tokens to word?:   echo test|ls>out
// unpack env variable into tokens if neccecary:  $CMD = echo test > out