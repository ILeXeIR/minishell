/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_env_lexes.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/07 10:04:38 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/19 11:15:58 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

#define SKIP_SPACE_CHAR 1
#define TRIM_EXPANDED_SINGLE_WORD -1
#define NO_ENV_EXPAND 0

/**
 * expand if spaces present
*/
int check_for_multiple_words_or_spaces(char	*expanded_str)
{
	int	expand_lexes_cnt;
	int	i;

	i = 0;
	expand_lexes_cnt = 0;
	// printf("expanded %s\n", expanded_str);
	while (expanded_str[i] != '\0')
	{
		if (expanded_str[i] == ' ' || expanded_str[i] == '\t')
		{
			while (expanded_str[i] == ' ' || expanded_str[i] == '\t')
				i++;
			if (expanded_str[i] != '\0') 
			{
				expand_lexes_cnt++;
				i++;
			}
			else if (expanded_str[i] == '\0')
				return (TRIM_EXPANDED_SINGLE_WORD);
		}
		else
			i++;
	}
	return (expand_lexes_cnt);
}

/**
 * trim str starting from j
*/
void	trim_str(int j, char *str)
{
	while(str[j] != '\0')
	{
		str[j] = '\0';
		j++;
	}
}

/**
 * 	make expander loop have str_part_str resume correctly
 * 
 * aa$var$PWD
 * $var ->   "echo test 123"
 * "echo" -> "aaecho" --> <aaecho>
 * 
 * --> + <test> <123>
 * (exp_from_env=TRUE)
 * 
 * "aa$var$PWD" -> remaining = "$PWD"
 * 
 * "$PWD" -> add strpart new
 * (shifted due to env_lex_expand=TRUE)
*/
void handle_remaining_str(t_insert_expand_tools	*tools, char	*original_strpart, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	int		total_len;
	int		new_start;
	int		new_len;
	char	*remaining_strpart;

	total_len = ft_strlen(original_strpart);
	new_start = tools->start + tools->len;
	new_len = total_len - new_start;
	if (new_len == 0)
	{
		free(original_strpart);
		return ;
	}
	remaining_strpart = ft_substr(original_strpart, new_start, new_len);
	if (!remaining_strpart)
		clean_and_exit(MALLOC_ERROR, buffer);
	free(original_strpart);
	// printf("remaining %s\n", remaining_strpart);
	if (remaining_strpart != NULL)
	{
		strpart_lstadd_back(str_part_lst, strpart_lstnew(remaining_strpart, NOQUOTES, buffer));
		tools->i = 0;
		strpart_lstlast(*str_part_lst)->shifted_due_to_env_lex_expand = TRUE;
	}
}

/**
 * aa$var$PWD
 * 
 * $var ->   "echo test 123"
 * 
 * "echo" -> "aaecho" --> <aaecho>
 * (exp_from_env=TRUE)
 * 
*/
void build_first_expanded_lex(t_insert_expand_tools	*tools, char	*expanded_substr, char	*original_strpart, t_quotes_part *latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	trim_str(tools->start + tools->len, latest_part->part);
	//has to combine previous strparts also
	char	*total_str;
	int		wild_card_from_within_a_quotes_part_present;
	total_str = NULL;
	wild_card_from_within_a_quotes_part_present = 0;
	//printf("normally joined\n");
	total_str = join_strparts_except_last(*str_part_lst, buffer, &wild_card_from_within_a_quotes_part_present);
	printf("trimmed =%s\n", latest_part->part);
	printf("total =%s\n", total_str);
	printf("trimmed =%s\n", latest_part->part);
	insert_expanded_str(expanded_substr, latest_part, tools, buffer);
	printf("new part =%s\n", latest_part->part);

	//if it doesnt start with ' '
	//lex new with old strparts
	//otherwise concat it
	if (latest_part->part[0] == ' ')
	{
		char *tmp_str;

		printf("total if start is ' ' =%s\n", total_str);
		if (total_str != NULL)
			lex_lstadd_back(&buffer->lexer_list, lex_lstnew(total_str, WORD, buffer));
		tmp_str = ft_strdup(&latest_part->part[1]);
		free(latest_part->part);
		// latest_part->part
		latest_part->part = tmp_str;
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_strdup(latest_part->part), WORD, buffer));
		lex_lstlast(buffer->lexer_list)->expanded_from_env = TRUE;
		// free(total_str);
	}
	else
	{
		char *tmp_str = total_str;
		total_str = ft_strjoin_v2(tmp_str, latest_part->part);
		free(tmp_str);
		printf("total =%s\n", total_str);
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(total_str, WORD, buffer));
		trim_str(0, latest_part->part);
		lex_lstlast(buffer->lexer_list)->expanded_from_env = TRUE;
	}
}

/**
 * aa$var$PWD
 * $var ->   "echo test 123"
 * "echo" -> "aaecho" --> <aaecho>
 * 
 * --> + <test> <123>
 * (exp_from_env=TRUE)
 * 
*/
void build_more_expanded_lexes(t_insert_expand_tools	*eetl_tools, char	*expanded_str, t_buffer *buffer)
{
	char	*expanded_substr = ft_substr(expanded_str, eetl_tools->start ,eetl_tools->len);

	// printf("expanded 2nd %s %d %d\n", expanded_substr , eetl_tools->start ,eetl_tools->len);
	if (scan_and_try_wildcard(expanded_substr, buffer, FALSE) != MATCHING)
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(expanded_substr, WORD, buffer));
	lex_lstlast(buffer->lexer_list)->expanded_from_env = TRUE;
}

int	check_if_last_expansion(char *expand_str_point)
{
	int	i;

	i = 0;
	while (expand_str_point[i] == ' ' || expand_str_point[i] == '\t')
		i++;
	if (expand_str_point[i] == '\0')
		return (TRUE);
	return (FALSE);
}


/**
 * preceding to first expanded lex
*/
void	parse_preceding_spaces(char	*expanded_str, t_insert_expand_tools	*eetl_tools)
{
	while (expanded_str[eetl_tools->i] == ' ' || expanded_str[eetl_tools->i] == '\t')
	{
		eetl_tools->i += SKIP_SPACE_CHAR;
		eetl_tools->space_preceding_first_lex = TRUE;
	}
}

/**
 * between lexers and after the last one
*/
int	parse_between_and_after_spaces(char	*expanded_str, t_insert_expand_tools	*eetl_tools)
{
	while (expanded_str[eetl_tools->i] == ' ' || expanded_str[eetl_tools->i] == '\t')
	{
		eetl_tools->i += SKIP_SPACE_CHAR;
	}
	if (expanded_str[eetl_tools->i] == '\0')
		return (END);
	else
		return (SUCCESS);
}

void	eetl_parse_word(char	*expanded_str, t_insert_expand_tools	*eetl_tools)
{
	while (expanded_str[eetl_tools->i] != ' ' && expanded_str[eetl_tools->i] != '\t' && expanded_str[eetl_tools->i] != '\0')
		eetl_tools->i++;
}

void	eetl_build_lex(t_parameter_pts_holder *p)
{
	char	*expanded_substr;
	char	*original_strpart;

	if (p->eetl_tools->eetl_build_lex_i == 0)
	{
		expanded_substr = ft_substr(p->expanded_str, p->eetl_tools->start, p->eetl_tools->len);
		original_strpart = ft_strdup(p->latest_part->part);
		build_first_expanded_lex(p->tools, expanded_substr, original_strpart, p->latest_part, p->str_part_lst, p->buffer);
		handle_remaining_str(p->tools, original_strpart, p->str_part_lst, p->buffer);
	}
	else
		build_more_expanded_lexes(p->eetl_tools, p->expanded_str, p->buffer);
}

void	put_pointers_in_holder_1(t_parameter_pts_holder	*p, t_insert_expand_tools	*eetl_tools, t_quotes_part	*latest_part, t_quotes_part	**str_part_lst, t_buffer	*buffer)
{
	p->eetl_tools = eetl_tools;
	p->latest_part = latest_part;
	p->str_part_lst = str_part_lst;
	p->buffer = buffer;
}

void	put_pointers_in_holder_2(t_parameter_pts_holder	*p, t_insert_expand_tools	*tools, char	*expanded_str)
{
	p->tools = tools;
	p->expanded_str = expanded_str;
}

void	reset_eetl_conditions(t_insert_expand_tools *eetl_tools)
{
	eetl_tools->space_preceding_first_lex = FALSE;
	eetl_tools->space_after_last_lex = FALSE;
}

/**
 * first env expanded lex:
 * if only 1 strpart? insert it
 * if multiple previous strparts, concat it to last one and lexnew
 * 
 * 
 * example: var="ls -l -a"
 * $var$PWD    --->   <ls> <-l> <-a$PWD>
 * 
 * the remaining str after('$PWD') has to be concatted to last env expanded lex
 * this $PWD will be expanded in next round of try_expander()
 * after try_expander() it will be dynamicly concatted
 * 
 * second and consecutives env expanded lexes:
 * lexnew and add with expanded str
 * set env_exp_lexes bool so that a following strpart can be dynamicly joined
 * 
 * 
 * env expand to lexes tools = eetl_tools
 * space padding decided with bools instead of index shifting?
*/
int	try_env_expand_to_lex_nodes(t_insert_expand_tools	*tools, char	*expanded_str, t_quotes_part	*latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	t_insert_expand_tools	eetl_tools;
	t_parameter_pts_holder	p;

	if (check_for_multiple_words_or_spaces(expanded_str) == NO_ENV_EXPAND || latest_part->type == DOUBLE_QUOTE)
		return (NOT_EXPANDED);
	init_index_tools(&eetl_tools);
	put_pointers_in_holder_1(&p, &eetl_tools, latest_part, str_part_lst, buffer);
	put_pointers_in_holder_2(&p, tools, expanded_str);
	while (expanded_str[eetl_tools.i] != '\0')
	{
		reset_eetl_conditions(&eetl_tools);
		if (eetl_tools.eetl_build_lex_i == 0)
			parse_preceding_spaces(expanded_str, &eetl_tools);
		else if (parse_between_and_after_spaces(expanded_str, &eetl_tools) == END)
			break ;
		eetl_tools.start = eetl_tools.i;
		eetl_parse_word(expanded_str, &eetl_tools);
		if ((expanded_str[eetl_tools.i] == ' ' || expanded_str[eetl_tools.i] == '\t') && check_if_last_expansion(&expanded_str[eetl_tools.i]))
			eetl_tools.space_after_last_lex = TRUE;
		eetl_tools.len = eetl_tools.i - eetl_tools.start;
		eetl_build_lex(&p);
		eetl_tools.eetl_build_lex_i++;
	}
	return (free(expanded_str), EXPANDED);
}

// void try_env_expand_to_words_in_quotes(t_insert_expand_tools	*tools, char	*expanded_str, t_quotes_part	*latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
// {

// 	// expanding envs into multiple words, contatting these on env_expanded_str

// 	// concating env_expanded_str unto expanded_str
// }