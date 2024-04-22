/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normal_lex_strparts_build.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 20:27:48 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/21 21:26:37 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

/**
 * normally apposed to during the while loop
 * when a lex/ new lex is expanded from env
*/
void	join_strparts_normally(t_quotes_part	*str_part_lst, t_buffer *buffer)
{
	char	*total_str;
	int		wild_card_from_within_a_quotes_part_present;

	wild_card_from_within_a_quotes_part_present = 0;
	total_str = join_strparts(str_part_lst, buffer,
			&wild_card_from_within_a_quotes_part_present);
	printf("hello %s\n", total_str);
	if (!total_str)
		return ;
	if (total_str[0] == '\0')
	{
		free(total_str);
		return ;
	}
	if (wild_card_from_within_a_quotes_part_present)
		lex_lstadd_back(&buffer->lexer_list,
			lex_lstnew(ft_strdup(total_str), WORD, buffer));
	else if (scan_and_try_wildcard(total_str, buffer, FALSE) != MATCHING)
		lex_lstadd_back(&buffer->lexer_list,
			lex_lstnew(ft_strdup(total_str), WORD, buffer));
	free(total_str);
}

void	post_joining_and_clearing_parts(int *start, int	*i,
	t_quotes_part	*str_part_lst, t_buffer *buffer)
{
	if (*i > *start && check_last_lex_node_if_came_from_env(buffer) == FALSE)
		join_strparts_normally(str_part_lst, buffer);
	if (buffer->lexer_list != NULL)
		lex_lstlast(buffer->lexer_list)->expanded_from_env = FALSE;
	clear_part_lst(str_part_lst);
}
