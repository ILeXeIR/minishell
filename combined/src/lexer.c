/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:13:48 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/14 09:57:44 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	clear_part_lst(t_quotes_part *str_part_lst)
{
	t_quotes_part	*tmp;

	while (str_part_lst != NULL)
	{
		tmp = str_part_lst->next;
		if (str_part_lst->part != NULL)
			free(str_part_lst->part);
		free(str_part_lst);
		str_part_lst = tmp;
	}
}

static void	try_word(int *start, char *line, int	*i, t_buffer *buffer)
{
	t_quotes_part	*str_part_lst;
	char			*total_str;

	str_part_lst = NULL;
	while (line[*i] != '\0')
	{
		if (ft_strchr(" <>|&()", line[*i]) != NULL || ft_strncmp(&line[*i], "&&", 2) == 0)
			break ;
		if (line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE)
			buffer->exit_status = try_quotes_str(line, i, &str_part_lst);
		else
			buffer->exit_status = try_noquotes_str(line, i, &str_part_lst);
		try_expander(&str_part_lst, buffer);
		if (ft_strchr(" <>|&()", line[*i]) != NULL || ft_strncmp(&line[*i], "&&", 2) == 0)
			break ;
	}
	if (*i > *start)
	{
		total_str = join_strparts(str_part_lst, buffer);
		if (!total_str)
			return ;
			// printf("gotcha\n");
		if (scan_and_try_wildcard(total_str, buffer) != MATCHING)
			lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_strdup(total_str), WORD));
		clear_part_lst(str_part_lst);
		free(total_str);
	}
	while (line[*i] == ' ')
		(*i)++;
}

static void	try_tokens(char *line, int	*i, t_buffer *buffer)
{
	// printf("\n line point: %s\n", &line[*i]);
	if (ft_strncmp(&line[*i], "<<", 2) == 0)
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, HEREDOC));
		*i += 2;
	}
	else if (ft_strncmp(&line[*i], ">>", 2) == 0)
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, APPEND));
		*i += 2;
	}
	else if (ft_strncmp(&line[*i], "&&", 2) == 0)
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, AND_OPERATOR));
		// printf("yes\n");
		*i += 2;
	}
	else if (line[*i] == '(')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, PARENTHESIS_BEGIN));
		// printf("found (\n");
		(*i)++;
	}
	else if (line[*i] == ')')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, PARENTHESIS_END));
		// printf("found )\n");
		(*i)++;
	}
	else if (ft_strncmp(&line[*i], "||", 2) == 0)
	{
		// printf("yes 2\n");
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, OR_OPERATOR));
		*i += 2;
	}
	else if (line[*i] == '<')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, IN));
		(*i)++;
	}
	else if (line[*i] == '>')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, OUT));
		(*i)++;
	}
	else if (line[*i] == '|')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, PIPE));
		(*i)++;
	}
}

/*
	puts either a token or a word into the next node
	handling newlines also needed??
*/
int	lexer(char *line, t_buffer *buffer)
{
	int		len;
	int		i;
	int		start;

	buffer->lexer_list = NULL;
	i = 0;
	len = ft_strlen(line);
	while (i <= len)
	{
		start = i;
		// try_tokens(line, &i, buffer);
		try_word(&start, line, &i, buffer);
		try_tokens(line, &i, buffer);
		if (i == start)
			break ;
	}
	buffer->lex_ptrs = save_lex_ptrs(buffer->lexer_list);
	return (0);
}
// printf("i %d, start %d.  %s\n", i, start, &line[i]);
// printf("%s\n", &line[i]);

// what if adjecent tokens to word?:   echo test|ls>out
// unpack env variable into tokens if neccecary:  $CMD = echo test > out