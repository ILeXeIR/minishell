/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_part_joining.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 20:19:12 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/21 17:06:30 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

char	*join_strparts(t_quotes_part *str_part_lst,
	t_buffer *buffer, int *wild_card_quotes_check)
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

char	*join_strparts_except_last(t_quotes_part *str_part_lst,
	t_buffer *buffer, int *wild_card_quotes_check)
{
	int				str_len;
	char			*total_str;
	t_quotes_part	*cur_str_part;

	str_len = strpart_strlen(str_part_lst, TRUE);
	if (str_len <= 1)
		return ((char *)FALSE);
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

/**
 * joins whole new str_part to last expanded lex(by way of env)
 * 
 * this is when a part has been expanded into multiple lexes
 * 
*/
void	join_latest_str_part_to_last_lex(t_quotes_part *str_part_lst,
	t_buffer *buffer)
{
	t_lexer	*last_lex;

	last_lex = lex_lstlast(buffer->lexer_list);
	if (!last_lex)
		return ;
	if (last_lex->extra_space_if_new_strpart == FALSE)
	{
		expand_str(&last_lex->word, strpart_lstlast(str_part_lst)->part, buffer);
		scan_and_try_wildcard(last_lex->word, buffer, TRUE);
	}
	else
	{
		if (scan_and_try_wildcard(strpart_lstlast(str_part_lst)->part,
			buffer, FALSE) != MATCHING)
			lex_lstadd_back(&buffer->lexer_list,
				lex_lstnew(
					ft_strdup(strpart_lstlast(str_part_lst)->part),
					WORD, buffer));
	}
}
// if (last_lex->waiting_for_strpart)
//printf("dynamicly joined\n");
