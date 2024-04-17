/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word_parsing.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/18 12:31:08 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/17 18:30:01 by rverhoev         ###   ########.fr       */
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
	while (ft_strchr(" <>|&()\t", line[*i]) == NULL && !(line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE) && line[*i] != '\0' && ft_strncmp(&line[*i], "&&", 2) != 0)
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

int	strpart_strlen(t_quotes_part *cur_str_part, int except_last)
{
	int	str_len;

	str_len = 0;

	while (cur_str_part != NULL)
	{
		if (cur_str_part->next == NULL && except_last)
			return (str_len + SPACE_FOR_NULL_TERM);
		str_len += ft_strlen(cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	return (str_len + SPACE_FOR_NULL_TERM);
}

void	scan_part_on_wildcard_quote_check(t_quotes_part	*cur_str_part, int *wild_card_quotes_check)
{
	int i;
	
	i = 0;
	while (cur_str_part->part[i] != '\0')
	{
		if (cur_str_part->part[i] == '*' && (cur_str_part->type == SINGLE_QUOTE || cur_str_part->type == DOUBLE_QUOTE))
			*wild_card_quotes_check = 1;
		i++;
	}
}

char	*join_strparts(t_quotes_part *str_part_lst, t_buffer *buffer, int *wild_card_quotes_check)
{
	int				str_len;
	char			*total_str;
	t_quotes_part	*cur_str_part;

	str_len = strpart_strlen(str_part_lst, FALSE);
	total_str = malloc(sizeof(char) * str_len);
	if (!total_str)
		clean_and_exit(MALLOC_ERROR, buffer);
	total_str[0] = '\0';
	cur_str_part = str_part_lst;
	while (cur_str_part != NULL)
	{
		scan_part_on_wildcard_quote_check(cur_str_part, wild_card_quotes_check);
		ft_strcat(total_str, cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	return (total_str);
}

char	*join_strparts_except_last(t_quotes_part *str_part_lst, t_buffer *buffer, int *wild_card_quotes_check)
{
	int				str_len;
	char			*total_str;
	t_quotes_part	*cur_str_part;

	str_len = strpart_strlen(str_part_lst, TRUE);
	printf("len = %d\n", str_len);
	if (str_len <= 1)
		return (NULL);
	total_str = malloc(sizeof(char) * str_len);
	if (!total_str)
		clean_and_exit(MALLOC_ERROR, buffer);
	total_str[0] = '\0';
	cur_str_part = str_part_lst;
	while (cur_str_part != NULL)
	{
		if (cur_str_part->next == NULL)
			break ;
		scan_part_on_wildcard_quote_check(cur_str_part, wild_card_quotes_check);
		ft_strcat(total_str, cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	return (total_str);
}
