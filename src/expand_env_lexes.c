/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_env_lexes.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/07 10:04:38 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/17 18:12:50 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

#define SKIP_SPACE_CHAR 1
#define TRIM_EXPANDED_SINGLE_WORD -1
#define NO_ENV_EXPAND 0

/**
 * expand if spaces present
*/
static int check_for_multiple_words_or_spaces(char	*expanded_str)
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
static void	trim_str(int j, char *str)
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
void build_more_expanded_lexes(t_insert_expand_tools	*more_tools, char	*expanded_str, t_buffer *buffer)
{
	char	*expanded_substr = ft_substr(expanded_str, more_tools->start ,more_tools->len);

	// printf("expanded 2nd %s %d %d\n", expanded_substr , more_tools->start ,more_tools->len);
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
*/
int	try_env_expand_to_lex_nodes(t_insert_expand_tools	*tools, char	*expanded_str, t_quotes_part	*latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	t_insert_expand_tools	more_tools;
	int						building_lex_i;
	char					*expanded_substr;
	char					*original_strpart;

	init_index_tools(&more_tools);
	if (check_for_multiple_words_or_spaces(expanded_str) == NO_ENV_EXPAND || latest_part->type == DOUBLE_QUOTE)
		return (NOT_EXPANDED);
	// printf("env lex expanding \n");
	more_tools.i = 0;
	building_lex_i = 0;
	while (expanded_str[more_tools.i] != '\0')
	{
		// if first expanded
		if (building_lex_i == 0)
		{
			while (expanded_str[more_tools.i + 1] == ' ' || expanded_str[more_tools.i + 1] == '\t')
			{
				// spaces_pre = TRUE;
				more_tools.i += SKIP_SPACE_CHAR;
			}
			if (expanded_str[more_tools.i] == '\t')
				expanded_str[more_tools.i] = ' ';
		}
		else
		{
			while (expanded_str[more_tools.i] == ' ' || expanded_str[more_tools.i] == '\t')
			{
				// spaces_pre = TRUE;
				more_tools.i += SKIP_SPACE_CHAR;
			}
		}
		if (expanded_str[more_tools.i] == '\0')
			break ;
		more_tools.start = more_tools.i;
		if (expanded_str[more_tools.i] == ' ')
			more_tools.i += SKIP_SPACE_CHAR;
		while (expanded_str[more_tools.i] != ' ' && expanded_str[more_tools.i] != '\t' && expanded_str[more_tools.i] != '\0')
			more_tools.i++;
		if ((expanded_str[more_tools.i] == ' ' || expanded_str[more_tools.i] == '\t') && check_if_last_expansion(&expanded_str[more_tools.i]))
			more_tools.i++;
		more_tools.len = more_tools.i - more_tools.start;
		if (building_lex_i == 0)
		{
			expanded_substr = ft_substr(expanded_str, more_tools.start ,more_tools.len);
			original_strpart = ft_strdup(latest_part->part);
			build_first_expanded_lex(tools, expanded_substr, original_strpart, latest_part, str_part_lst, buffer);
			handle_remaining_str(tools, original_strpart, str_part_lst, buffer);
		}
		else
			build_more_expanded_lexes(&more_tools, expanded_str, buffer);
		building_lex_i++;
		// while (expanded_str[more_tools.i] == ' ' || expanded_str[more_tools.i] == '\t')
		// 	more_tools.i += SKIP_SPACE_CHAR;
	}
	free(expanded_str);
	return (EXPANDED);
}

// void try_env_expand_to_words_in_quotes(t_insert_expand_tools	*tools, char	*expanded_str, t_quotes_part	*latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
// {

// 	// expanding envs into multiple words, contatting these on env_expanded_str

// 	// concating env_expanded_str unto expanded_str
// }