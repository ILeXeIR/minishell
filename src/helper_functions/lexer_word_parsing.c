/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word_parsing.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/18 12:31:08 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/14 10:18:53 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


/*
	how to handle quotes?
*/
int	try_quotes_str(char *line, int	*i, t_quotes_part	**str_part_lst, t_buffer *buffer)
{
	int		begin_quote;
	int		start;
	int		len;
	char	*new_str;

	begin_quote = line[*i];
	(*i)++;
	start = *i;
	while (line[*i] != begin_quote)
	{
		if (line[*i] == '\0')
		{
			new_str = ft_substr(line, (start - 1), (*i) - (start - 1));
			if (!new_str)
				clean_and_exit(MALLOC_ERROR, buffer);
			strpart_lstadd_back(str_part_lst, strpart_lstnew(new_str, NOQUOTES, buffer));
			return (SUCCESS);
		}
		(*i)++;
	}
	len = (*i) - start;
	(*i)++;
	if (len == 0)
		return (SUCCESS);
	new_str = ft_substr(line, start, len);
	if (!new_str)
		clean_and_exit(MALLOC_ERROR, buffer);
	strpart_lstadd_back(str_part_lst, strpart_lstnew(new_str, begin_quote, buffer));
	return (SUCCESS);
}

int	try_noquotes_str(char *line, int *i, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	int		start;
	int		len;
	char	*new_str;

	start = *i;
	while (ft_strchr(" <>|&()", line[*i]) == NULL && !(line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE) && line[*i] != '\0' && ft_strncmp(&line[*i], "&&", 2) != 0)
		(*i)++;
	len = *i - start;
	// printf("line %s, i %d, start %d, len %d\n", line, *i, start, len);
	if (len != 0)
	{
		new_str = ft_substr(line, start, len);
		// if (!new_str)
		// 	clean_and_exit(MALLOC_ERROR, buffer);
		// printf("new %s\n", new_str);
		strpart_lstadd_back(str_part_lst, strpart_lstnew(new_str, NOQUOTES, buffer));
	}
	return (SUCCESS);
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

char	*join_strparts(t_quotes_part *str_part_lst, t_buffer *buffer)
{
	int				str_len;
	char			*total_str;
	t_quotes_part	*cur_str_part;

	str_len = strpart_strlen(str_part_lst);
	total_str = malloc(sizeof(char) * str_len);
	if (!total_str)
		clean_and_exit(MALLOC_ERROR, buffer);
	total_str[0] = '\0';
	cur_str_part = str_part_lst;
	while (cur_str_part != NULL)
	{
		ft_strcat(total_str, cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	return (total_str);
}

