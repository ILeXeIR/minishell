/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eetl_build_first_lex.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 14:19:11 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/21 17:26:23 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

void	preceding_space_case_build_lex(t_quotes_part **str_part_lst,
	t_quotes_part *latest_part, t_buffer *buffer)
{
	char	*tmp_str;
	char	*total_str;
	int		wild_card_from_within_a_quotes_part_present;

	wild_card_from_within_a_quotes_part_present = 0;
	total_str = join_strparts_except_last(*str_part_lst, buffer,
			&wild_card_from_within_a_quotes_part_present);
	if (total_str != (char *)FALSE)//!!!!!why
		lex_lstadd_back(&buffer->lexer_list,
			lex_lstnew(total_str, WORD, buffer));
	tmp_str = ft_strdup(&latest_part->part[1]);
	free(latest_part->part);
	latest_part->part = tmp_str;
	if (!wild_card_from_within_a_quotes_part_present)
	{
		if (scan_and_try_wildcard(latest_part->part, buffer, FALSE) != MATCHING)
			lex_lstadd_back(&buffer->lexer_list,
				lex_lstnew(ft_strdup(latest_part->part), WORD, buffer));
	}
	else
		lex_lstadd_back(&buffer->lexer_list,
			lex_lstnew(ft_strdup(latest_part->part), WORD, buffer));
	lex_lstlast(buffer->lexer_list)->expanded_from_env = TRUE;
}
// printf("total if start is ' ' =%s\n", total_str);

void	joining_strpart_to_env_expanded_lex(t_quotes_part *latest_part,
	t_buffer *buffer)
{
	char	*total_str;

	total_str = ft_strjoin_v2(lex_lstlast(buffer->lexer_list)->word,
			latest_part->part);
	if (!total_str)
		clean_and_exit(MALLOC_ERROR, buffer);
	free(lex_lstlast(buffer->lexer_list)->word);
	lex_lstlast(buffer->lexer_list)->word = total_str;
	trim_str(0, latest_part->part);
}

/**
 * no preceding spaces in expanded str.
 * lexes preceding
*/
void	build_default_case(t_parameter_pts_holder *p)
{
	if (p->latest_part->type == NOQUOTES)
	{
		if (scan_and_try_wildcard(p->latest_part->part,
				p->buffer, FALSE) != MATCHING)
			lex_lstadd_back(&p->buffer->lexer_list,
				lex_lstnew(ft_strdup(p->latest_part->part),
					WORD, p->buffer));
	}
	else
		lex_lstadd_back(&p->buffer->lexer_list,
			lex_lstnew(ft_strdup(p->latest_part->part), WORD, p->buffer));
}

/**
 * aa$var$PWD
 * 
 * $var ->   "echo test 123"
 * "echo" -> "aaecho" --> <aaecho>
 * (exp_from_env=TRUE)
*/
void	build_first_expanded_lex(t_parameter_pts_holder *p,
	char *expanded_substr, char	*original_strpart)
{
	trim_str(p->tools->start + p->tools->len, p->latest_part->part);
	insert_expanded_str_into_latest_part(expanded_substr,
		p->latest_part, p->tools, p->buffer);
	if (p->latest_part->part[0] == ' ')
	{
		preceding_space_case_build_lex(p->str_part_lst,
			p->latest_part, p->buffer);
	}
	else if (lex_lstlast(p->buffer->lexer_list) == NULL)
	{
		build_default_case(p);
	}
	else if (lex_lstlast(p->buffer->lexer_list)->expanded_from_env == TRUE)
	{
		joining_strpart_to_env_expanded_lex(p->latest_part, p->buffer);
	}
	else
	{
		build_default_case(p);
	}
}
// printf("total =%s\n", total_str);
// printf("lexlast: =%s\n", lex_lstlast(buffer->lexer_list)->word);
// printf("trimmed =%s\n", latest_part->part);
// printf("total =%s\n", total_str);
// printf("trimmed =%s\n", latest_part->part);
// printf("new part =%s\n", latest_part->part);