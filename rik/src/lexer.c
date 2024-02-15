/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:13:48 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/10 15:28:17 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdint.h>

#define ALLOCFAIL -11

static void	try_normal_word(int *start, char *line, int	*i, t_lexer **lex_lst)
{
	int	len;

	*start = *i;
	while (ft_strchr(" <>|", line[*i]) == NULL && line[*i] != '\0') //&& line[*i] != 34 && line[*i] != 39
		(*i)++;
	len = *i - *start;
	if (len != 0)
		lex_lstadd_back(lex_lst, lex_lstnew(ft_substr(line, *start, len), WORD));
	if (line[*i] == ' ')
		(*i)++;
}


/*
	how to handle quotes?
*/
static void	try_quotes_str(char *line, int	*i, t_lexer **lex_lst)
{
	int	start;
	int	len;

	if (line[*i] == '\"')
	{
		(*i)++;
		start = *i;
		while (line[*i] != '\"' && line[*i] != '\0')
			(*i)++;
		len = *i - start;
		lex_lstadd_back(lex_lst, lex_lstnew(ft_substr(line, start, len), WORD));
		(*i)++;
	}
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

	size = t_lexer_size(lexer);
	lex_ptr_array = malloc(sizeof(uintptr_t) * (size) + 1);
	if (!lex_ptr_array)
		return (ALLOCFAIL);
	cur_lex = lexer;
	i = 0;
	while (i < size)
	{
		lex_ptr_array[i] = (uintptr_t)cur_lex;
		cur_lex->ptr_to_ptr_array = (void **)&lex_ptr_array; 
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
	char	**split_line;
	int		len;
	int		i;
	int		start;
	t_lexer	*lex_lst;
	t_lexer	*current;

	lex_lst = NULL;
	i = 0;
	len = ft_strlen(line);
	start = 0;
	while (i <= len)
	{
		try_normal_word(&start, line, &i, &lex_lst);
		// try_quotes_str(line, &i, &lex_lst);
		try_tokens(line, &i, &lex_lst);
		// printf("%s\n", &line[i]);
		if (i == start)
			break;
	}
	// save_lex_ptrs(lex_lst);
	return (lex_lst);
}
// what if adjecent tokens to word?:   echo test|ls>out
// unpack env variable into tokens if neccecary:  $CMD = echo test > out