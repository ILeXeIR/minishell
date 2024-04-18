/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   try_word.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 13:24:48 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/18 14:19:03 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

static void	post_joining_and_clearing_parts(int *start, char *line, int	*i, t_quotes_part	*str_part_lst, t_buffer *buffer)
{
	if (*i > *start && check_last_lex_node_if_came_from_env(buffer) == FALSE)
		join_strparts_normally(str_part_lst, buffer);

	// if (buffer->lexer_list != NULL)
	// 	lex_lstlast(buffer->lexer_list)->expanded_from_env = FALSE;
	clear_part_lst(str_part_lst);
}

int	check_to_continue(char *line, int	*i)
{
	if (ft_strchr(" <>|&()\t", line[*i]) != NULL || ft_strncmp(&line[*i], "&&", 2) == 0)
		return (FALSE);
	return (TRUE);
}

/**
 * resetting last_lex->expanded_from_env to FALSE 
 * when done. so next round may make fresh new lexes(instead of concating strpart to last lex)
 * 
 * joining of strpart to last lex expanded lex:
 * check_last_lex_node_if_came_from_env()  strpart comes from new try_quotes
 * 
 * last_strpart_shifted_for_env_expanded()  strpart comes from old try_quotes
*/
void	try_word(int *start, char *line, int	*i, t_buffer *buffer)
{
	t_quotes_part	*str_part_lst;

	str_part_lst = NULL;
	while (line[*i] != '\0' && check_to_continue(line, i))
	{
		if (line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE)
			try_quotes_str(line, i, &str_part_lst, buffer);
		else
			try_noquotes_str(line, i, &str_part_lst, buffer);
		if (check_last_lex_node_if_came_from_env(buffer) == TRUE)
			join_latest_str_part_to_last_lex(str_part_lst, buffer);
		try_expander(&str_part_lst, buffer, &line[*i]);
		if (last_strpart_shifted_for_env_expanded(str_part_lst) == TRUE)
			join_latest_str_part_to_last_lex(str_part_lst, buffer);
	}
	post_joining_and_clearing_parts(start, line,&i, str_part_lst, buffer);
	while (line[*i] == ' ' || line[*i] == '\t')
		(*i)++;
}
