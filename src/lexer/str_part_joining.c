/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_part_joining.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 20:19:12 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/25 11:03:16 by rverhoev         ###   ########.fr       */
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

int	scan_strparts_quotes_for_wildcard_check(t_quotes_part *str_part_lst,
	t_buffer *buffer)
{
	int				wild_card_quotes_check;
	t_quotes_part	*cur_str_part;

	wild_card_quotes_check = 0;
	cur_str_part = str_part_lst;
	while (cur_str_part != NULL)
	{
		scan_part_on_wildcard_quote_check(cur_str_part,
			&wild_card_quotes_check);
		cur_str_part = cur_str_part->next;
	}
	return (wild_card_quotes_check);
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
	int		wild_card_quotes_check;
	char	*joined_strparts;
	char	*tmp_str;

	wild_card_quotes_check = scan_strparts_quotes_for_wildcard_check
		(str_part_lst, buffer);
	tmp_str = join_strparts_except_last(str_part_lst, buffer);
	printf("lateststrpart %s\n", strpart_lstlast(str_part_lst)->part);

	// if (tmp_str == (char *)FALSE)
	// 	return ;
	// if (tmp_str == NULL)
	// 	clean_and_exit(MALLOC_ERROR, buffer);
	joined_strparts = ft_strjoin_v2(tmp_str, strpart_lstlast(str_part_lst)->part);
	// if (joined_strparts == NULL)
	// 	clean_and_exit(MALLOC_ERROR, buffer);
	printf("join latest dynamic %s\n", joined_strparts);
	empty_and_reset_parts(str_part_lst);
	if (last_lex->extra_space_if_new_strpart == FALSE)
	{
		// build_preceding_strpart_into_lex()

		expand_str(&last_lex->word,
			joined_strparts, buffer);
		scan_and_try_wildcard(last_lex->word, buffer, TRUE);
	}
	else
	{
		if (joined_strparts[0] == '\0')
			return ;
		if (scan_and_try_wildcard(joined_strparts,
				buffer, FALSE) != MATCHING)
			lex_lstadd_back(&buffer->lexer_list,
				lex_lstnew(
					ft_strdup(joined_strparts),
					WORD, buffer));
	}
	free(joined_strparts);
	lex_lstlast(buffer->lexer_list)->dynamic_joining = TRUE;
}
// if (last_lex->waiting_for_strpart)
//printf("dynamicly joined\n");
