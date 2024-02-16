/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:13:48 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/16 14:47:23 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdint.h>

#define ALLOCFAIL -11
#define END -10

/*
	how to handle quotes?
*/
static int	try_quotes_str(char *line, int	*i, t_quotes_part	**str_part_lst)
{
	int				begin_quote;
	int				start;
	int				len;

	begin_quote = line[*i];
	(*i)++;
	start = *i;
	while (line[*i] != begin_quote)
	{
		if (line[*i] == '\0')
			return (END);//?? 
		(*i)++;
	}
	// printf("i = %d\n", *i);
	len = (*i) - start;
	(*i)++;
	if (len == 0)
		return (END);
	strpart_lstadd_back(str_part_lst, strpart_lstnew(ft_substr(line, start, len), begin_quote));
	return (0);
}

static int	try_noquotes_str(char *line, int	*i, t_quotes_part	**str_part_lst)
{
	int	start;
	int	len;

	start = *i;
	while (ft_strchr(" <>|", line[*i]) == NULL && !(line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE) && line[*i] != '\0')
		(*i)++;
	len = *i - start;
	if (len != 0)
		strpart_lstadd_back(str_part_lst, strpart_lstnew(ft_substr(line, start, len), NOQUOTES));
	return (0);
}

static	int	strpart_strlen(t_quotes_part *cur_str_part)
{
	int	str_len;

	str_len = 0;

	while (cur_str_part != NULL)
	{
		str_len += ft_strlen(cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	str_len++;
	return (str_len);
}

char *join_strparts(t_quotes_part *str_part_lst)
{
	int				str_len;
	char			*total_str;
	t_quotes_part	*cur_str_part;

	str_len = strpart_strlen(str_part_lst);
	total_str = malloc(sizeof(char) * str_len);
	if (!total_str)
		return ((char *)ALLOCFAIL);
	total_str[0] = '\0';
	cur_str_part = str_part_lst;
	while (cur_str_part != NULL)
	{
		ft_strcat(total_str, cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	return (total_str);
}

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
	}
	while (line[*i] == ' ')
		(*i)++;
}

static void	try_tokens(char *line, int	*i, t_lexer **lex_lst)
{
	if (ft_strncmp(&line[*i], "<<", 2) == 0)
	{
		lex_lstadd_back(lex_lst, lex_lstnew(ft_strdup("<<"), HEREDOC));
		*i += 2;
	}
	else if (ft_strncmp(&line[*i], ">>", 2) == 0)
	{
		lex_lstadd_back(lex_lst, lex_lstnew(ft_strdup(">>"), APPEND));
		*i += 2;
	}
	else if (line[*i] == '<')
	{
		lex_lstadd_back(lex_lst, lex_lstnew(ft_strdup("<"), IN));
		(*i)++;
	}
	else if (line[*i] == '>')
	{
		lex_lstadd_back(lex_lst, lex_lstnew(ft_strdup(">"), OUT));
		(*i)++;
	}
	else if (line[*i] == '|')
	{
		lex_lstadd_back(lex_lst, lex_lstnew(ft_strdup("|"), PIPE));
		(*i)++;
	}
}

int	save_lex_ptrs(t_lexer *lexer)
{
	int			i;
	int			size;
	t_lexer		*cur_lex;
	uintptr_t	*lex_ptr_array;

	size = cmd_lex_size(lexer);
	lex_ptr_array = malloc(sizeof(uintptr_t) * (size) + 1);
	if (!lex_ptr_array)
		return (ALLOCFAIL);
	cur_lex = lexer;
	i = 0;
	while (i < size)
	{
		lex_ptr_array[i] = (uintptr_t)cur_lex;
		cur_lex =  cur_lex->next;
		if (cur_lex == NULL)
			break;
		i++;
	}
	lex_ptr_array[i] = (uintptr_t)NULL;
	return (0);
}

/*
	puts either a token or a word into the next node

	handling newlines also needed??
*/
t_lexer *lexer(char *line)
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
	return (lex_lst);
}
// printf("i %d, start %d.  %s\n", i, start, &line[i]);
// printf("%s\n", &line[i]);

// what if adjecent tokens to word?:   echo test|ls>out
// unpack env variable into tokens if neccecary:  $CMD = echo test > out