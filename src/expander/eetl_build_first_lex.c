/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eetl_build_first_lex.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 14:19:11 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/25 13:30:44 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

char	*join_strparts_except_last(t_quotes_part *str_part_lst,
	t_buffer *buffer)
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
		ft_strcat(total_str, cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	return (total_str);
}

int	join_previous_parts_to_str(t_parameter_pts_holder *p,
	char	**totalstr, int *wild_card_quotes_check)
{
	char	*tmpstr;

	*wild_card_quotes_check = scan_strparts_quotes_for_wildcard_check
		(*p->str_part_lst, p->buffer);
	tmpstr = join_strparts_except_last(*p->str_part_lst, p->buffer);
	if (tmpstr == (char *)FALSE && *p->original_pre_env == '\0')
		return (ERROR);
	*totalstr = ft_strjoin_v2(tmpstr, p->original_pre_env);
	if (tmpstr != (char *)FALSE)
		free(tmpstr);
	if (!*totalstr)
		clean_and_exit(MALLOC_ERROR, p->buffer);
	return (SUCCESS);
}

void	build_new_lex(t_parameter_pts_holder *p, 
	int *wild_card_quotes_check, char	*totalstr)
{
	if (!*wild_card_quotes_check)
	{
		if (scan_and_try_wildcard(totalstr, p->buffer, FALSE) != MATCHING)
			lex_lstadd_back(&p->buffer->lexer_list,
				lex_lstnew(totalstr, WORD, p->buffer));
	}
	else
		lex_lstadd_back(&p->buffer->lexer_list,
			lex_lstnew(totalstr, WORD, p->buffer));
}

void	build_preceding_strpart_into_lex(t_parameter_pts_holder *p,
	char	*original_pre_strpart)
{
	int		wild_card_quotes_check;
	char	*totalstr;

	if (join_previous_parts_to_str(p, &totalstr, &wild_card_quotes_check) == ERROR)
		return ;
	build_new_lex(p, &wild_card_quotes_check, totalstr);
	printf("lexlast =%s\n", lex_lstlast(p->buffer->lexer_list)->word);
}


//join preceding except expanded part and lexnew
//lexnew with expanded part
void	preceding_space_case_build_lex(t_parameter_pts_holder *p,
	char	*original_pre_strpart, char *expanded_substr)
{
	int		wild_card_quotes_check;
	char	*totalstr;
	char	*tmpstr;

	// printf("lexlen = %d\n", strpart_strlen(*p->str_part_lst, 0));
	printf("pre = %s\n", original_pre_strpart);
	// if (*original_pre_strpart != '\0')
	build_preceding_strpart_into_lex(p, original_pre_strpart);
	lex_lstadd_back(&p->buffer->lexer_list,
		lex_lstnew(ft_strdup(expanded_substr), WORD, p->buffer));
	lex_lstlast(p->buffer->lexer_list)->dynamic_joining = TRUE;
}
// printf("total if start is ' ' =%s\n", total_str);

void	joining_strpart_to_env_expanded_lex(t_parameter_pts_holder *p,
	t_quotes_part *latest_part,
	t_buffer *buffer)
{
	char	*total_str;

	total_str = ft_strjoin_v2(lex_lstlast(buffer->lexer_list)->word,
			p->expanded_substr);
	printf("old %s\n", total_str);
	if (!total_str)
		clean_and_exit(MALLOC_ERROR, buffer);
	// free(lex_lstlast(buffer->lexer_list)->word);
	lex_lstlast(buffer->lexer_list)->word = total_str;
}

/**
 * no preceding spaces in expanded str.
 * lexes preceding
*/
void	build_default_case(t_parameter_pts_holder *p)
{
	char	*total_str;
	char	*tmp_str;
	char	*total_str_2;
	char	*total_str_3;
	int		wild_card_quotes_check;

	if (join_previous_parts_to_str(p, &total_str, &wild_card_quotes_check) == ERROR)
	{
		total_str_2 = ft_strdup(p->expanded_substr);
		if (!total_str_2)
			clean_and_exit(MALLOC_ERROR, p->buffer);
		if (lex_lstlast(p->buffer->lexer_list) == NULL
			|| lex_lstlast(p->buffer->lexer_list)->extra_space_if_new_strpart == TRUE
			|| lex_lstlast(p->buffer->lexer_list)->dynamic_joining == FALSE)
			build_new_lex(p, &wild_card_quotes_check, total_str_2);
		else
		{
			total_str_3 = ft_strjoin_v2(lex_lstlast(p->buffer->lexer_list)->word, total_str_2);
			free(lex_lstlast(p->buffer->lexer_list)->word);
			lex_lstlast(p->buffer->lexer_list)->word = total_str_3;
		}
		return ;
	}
	total_str_2 = ft_strjoin_v2(total_str, p->expanded_substr);
	if (!total_str_2)
		clean_and_exit(MALLOC_ERROR, p->buffer);
	free(total_str);
	if (lex_lstlast(p->buffer->lexer_list) == NULL
		|| lex_lstlast(p->buffer->lexer_list)->extra_space_if_new_strpart == TRUE
		|| lex_lstlast(p->buffer->lexer_list)->dynamic_joining == FALSE)
		build_new_lex(p, &wild_card_quotes_check, total_str_2);
	else
	{
		total_str_3 = ft_strjoin_v2(lex_lstlast(p->buffer->lexer_list)->word, total_str_2);
		free(lex_lstlast(p->buffer->lexer_list)->word);
		lex_lstlast(p->buffer->lexer_list)->word = total_str_3;
	}
}

/**
 * aa$var$PWD
 * 
 * $var ->   "echo test 123"
 * "echo" -> "aaecho" --> <aaecho>
 * (exp_from_env=TRUE)
*/
void	build_first_expanded_lex(t_parameter_pts_holder *p,
	char *expanded_substr, char	*original_pre_strpart)
{
	// trim_str(p->tools->start + p->tools->len, p->latest_part->part);
	// insert_expanded_str_into_latest_part(expanded_substr,
	// 	p->latest_part, p->tools, p->buffer);

	if (p->eetl_tools->space_preceding_first_lex == TRUE)
	{
		printf("case1\n");
		preceding_space_case_build_lex(p, original_pre_strpart, expanded_substr);
	}
	else if (lex_lstlast(p->buffer->lexer_list) == NULL)
	{
		printf("case2\n");
		build_default_case(p);
	}
	else if (lex_lstlast(p->buffer->lexer_list)->dynamic_joining == TRUE
		&& lex_lstlast(p->buffer->lexer_list)->extra_space_if_new_strpart == FALSE)
	{
		printf("case3\n");
		build_default_case(p);
		// joining_strpart_to_env_expanded_lex(p, p->latest_part, p->buffer);
	}
	else
	{
		printf("case4\n");
		build_default_case(p);
	}
}
// printf("total =%s\n", total_str);
// printf("lexlast: =%s\n", lex_lstlast(buffer->lexer_list)->word);
// printf("total =%s\n", total_str);
// printf("trimmed =%s\n", latest_part->part);
// printf("new part =%s\n", latest_part->part);