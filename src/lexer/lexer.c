/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:13:48 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/18 13:24:47 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	clear_part_lst(t_quotes_part *str_part_lst)
{
	t_quotes_part	*tmp;

	while (str_part_lst != NULL)
	{
		tmp = str_part_lst->next;
		if (str_part_lst->part != NULL)
			free(str_part_lst->part);
		free(str_part_lst);
		str_part_lst = tmp;
	}
}

/**
 * target ptr will be replaced by expanded
*/
void	expand_str(char	**target_to_expand_ptr, char *str2, t_buffer *buffer)
{
	char	*target_tmp_str;

	(void)buffer;
	target_tmp_str = ft_strdup(*target_to_expand_ptr);
	free(*target_to_expand_ptr);
	*target_to_expand_ptr = ft_strjoin_v2(target_tmp_str, str2);
	free(target_tmp_str);
}

/**
 * joins whole new str_part to last expanded lex(by way of env)
*/
static void join_latest_str_part_to_last_lex(t_quotes_part *str_part_lst, t_buffer *buffer)
{
	t_lexer	*last_lex;

	//printf("dynamicly joined\n");
	last_lex = lex_lstlast(buffer->lexer_list);
	expand_str(&last_lex->word, strpart_lstlast(str_part_lst)->part, buffer);
	scan_and_try_wildcard(last_lex->word, buffer, TRUE);
}

/**
 * normally apposed to during the while loop when a lex/ new lex is expanded from env
*/
void	join_strparts_normally(t_quotes_part	*str_part_lst, t_buffer *buffer)
{
	char	*total_str;
	int		wild_card_from_within_a_quotes_part_present;

	wild_card_from_within_a_quotes_part_present = 0;
	//printf("normally joined\n");
	total_str = join_strparts(str_part_lst, buffer, &wild_card_from_within_a_quotes_part_present);
	if (!total_str)
		return ;
	if (wild_card_from_within_a_quotes_part_present)
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_strdup(total_str), WORD, buffer));
	else if (scan_and_try_wildcard(total_str, buffer, FALSE) != MATCHING)
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_strdup(total_str), WORD, buffer));
	free(total_str);
}

static int	check_last_lex_node_if_came_from_env(t_buffer *buffer)
{
	if (buffer->lexer_list != NULL)
	{
		if (lex_lstlast(buffer->lexer_list)->expanded_from_env == TRUE)
			return (TRUE);
		else
			return (FALSE);
	}
	return (FALSE);
}

/**
 * after a env lexes expansion, the strpart_str was shifted
 * with remaining str a new strpart is made
 * this is eventually still expanded in expander(insertion)
 * and eventually this has to be added to last lex
*/
static int	last_strpart_shifted_for_env_expanded(t_quotes_part	*str_part_lst)
{
	if (str_part_lst != NULL)
	{
		if (strpart_lstlast(str_part_lst)->shifted_due_to_env_lex_expand == TRUE)
			return (TRUE);
		else
			return (FALSE);
	}
	return (FALSE);
}



/**
 * or if its space
*/
int	check_non_printable(char *line)
{
	int	i;

	i = 0;
	while (line[i] != '\0')
	{
		if (ft_isprint(line[i]) == TRUE && line[i] != ' ')
			return (FALSE);
		i++;
	}
	return (TRUE);
}
