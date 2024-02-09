/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rik <rik@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:13:48 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/09 11:14:34 by rik              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	try_normal_word(char *line, int	*i, t_lexer **lex_lst)
{
	int	start;
	int	len;

	start = *i;
	while (ft_strchr(" <>|", line[*i]) == NULL && line[*i] != '\0') //&& line[*i] != 34 && line[*i] != 39
		(*i)++;
	len = *i - start;
	if (len != 0)
		ft_lstadd_back(lex_lst, ft_lstnew(ft_substr(line, start, len), WORD));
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
		ft_lstadd_back(lex_lst, ft_lstnew(ft_substr(line, start, len), WORD));
		(*i)++;
	}
}

static void	try_tokens(char *line, int	*i, t_lexer **lex_lst)
{
	if (ft_strncmp(&line[*i], "<<", 2) == 0)
	{
		ft_lstadd_back(lex_lst, ft_lstnew(NULL, HEREDOC));
		*i += 2;
	}
	else if (ft_strncmp(&line[*i], ">>", 2) == 0)
	{
		ft_lstadd_back(lex_lst, ft_lstnew(NULL, APPEND));
		*i += 2;
	}
	else if (line[*i] == '<')
	{
		ft_lstadd_back(lex_lst, ft_lstnew(NULL, OUT));
		(*i)++;
	}
	else if (line[*i] == '>')
	{
		ft_lstadd_back(lex_lst, ft_lstnew(NULL, OUT));
		(*i)++;
	}
	else if (line[*i] == '|')
	{
		ft_lstadd_back(lex_lst, ft_lstnew(NULL, OUT));
		(*i)++;
	}
}

/*
	puts either a token or a word into the next node
*/
t_lexer *lexer(char *line)
{
	char	**split_line;
	int		size;
	int		i;
	t_lexer	*lex_lst;
	t_lexer	*current;

	lex_lst = NULL;
	i = 0;
	while (line[i] != '\0')
	{
		try_normal_word(line, &i, &lex_lst);
		// try_quotes_str(line, &i, &lex_lst);
		try_tokens(line, &i, &lex_lst);
	}
	return (lex_lst);
}
// what if adjecent tokens to word?:   echo test|ls>out
// unpack env variable into tokens if neccecary:  $CMD = echo test > out