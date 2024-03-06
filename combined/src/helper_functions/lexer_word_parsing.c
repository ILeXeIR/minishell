/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word_parsing.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/18 12:31:08 by rverhoev          #+#    #+#             */
/*   Updated: 2024/03/06 13:56:45 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


/*
	how to handle quotes?
*/
int	try_quotes_str(char *line, int	*i, t_quotes_part	**str_part_lst)
{
	int	begin_quote;
	int	start;
	int	len;

	begin_quote = line[*i];
	(*i)++;
	start = *i;
	while (line[*i] != begin_quote)
	{
		if (line[*i] == '\0')
			return (END);//?? 
		(*i)++;
	}
	len = (*i) - start;
	(*i)++;
	if (len == 0)
		return (END);
	strpart_lstadd_back(str_part_lst, strpart_lstnew(ft_substr(line, start, len), begin_quote));
	return (0);
}

int	try_noquotes_str(char *line, int *i, t_quotes_part **str_part_lst)
{
	int	start;
	int	len;

	start = *i;
	while (ft_strchr(" <>|", line[*i]) == NULL && !(line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE) && line[*i] != '\0')
		(*i)++;
	len = *i - start;
	// printf("line %s, i %d, start %d, len %d\n", line, *i, start, len);
	if (len != 0)
		strpart_lstadd_back(str_part_lst, strpart_lstnew(ft_substr(line, start, len), NOQUOTES));
	return (0);
}

int	strpart_strlen(t_quotes_part *cur_str_part)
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

char	*join_strparts(t_quotes_part *str_part_lst)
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

