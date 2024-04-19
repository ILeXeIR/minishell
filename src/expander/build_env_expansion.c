/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_env_expansion.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 20:59:20 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/19 10:05:56 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

/**
 * tries to insert expanded str into 
 * 
 * if expanded_str was empty, ?????
*/
t_expand_code build_expanded_into_latest_strpart(t_insert_expand_tools *tools, t_quotes_part *latest_part, char **expanded_str, t_buffer *buffer)
{
	if ((*expanded_str)[0] != '\0')
	{
		insert_expanded_str(*expanded_str, latest_part, tools, buffer);
		tools->i = tools->start;
	}
	else
	{
		// is expanded_str still malloced?
		ft_strcpy(&latest_part->part[tools->start - 1], &latest_part->part[tools->i]);
		tools->i = tools->start - 1;
		free(*expanded_str);
		return (NOT_EXPANDED);
	}
	return (EXPANDED);
}

/**
 * if len after '$' == 0, create build empty string
 * 
*/
void try_build_expanded_str(t_insert_expand_tools *tools, t_quotes_part *latest_part, char **expanded_str, t_buffer *buffer)
{
	char *compare_key;
	char *found_str;

	tools->len = tools->i - tools->start;
	if (tools->len == 0)
	{
		found_str = "";
		*expanded_str = ft_strdup(found_str);
		if (!*expanded_str)
			clean_and_exit(MALLOC_ERROR, buffer);
		return ;
	}
	else
	{
		compare_key = ft_substr(latest_part->part, tools->start, tools->len);
		if (!compare_key)
			clean_and_exit(MALLOC_ERROR, buffer);
		found_str = get_env_value(buffer->env_list, compare_key, NULL);
		if (!found_str)
			found_str = "";
		*expanded_str = ft_strdup(found_str);
		if (!*expanded_str)
			clean_and_exit(MALLOC_ERROR, buffer);
		free(compare_key);
		compare_key = NULL;
	}
}

/**
 * insert expanded str into strpart
 *
 * unless found a multiple word variable
 */
t_expand_code build_expanded_part(t_insert_expand_tools *tools, t_quotes_part *latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	char	*expanded_str;

	tools->i++;
	tools->start = tools->i;
	if (latest_part->part[tools->i] == '?')
	{
		tools->len = 1;
		expand_errno_case(&expanded_str, tools, buffer); //!! $?$PWD not yet ?
		insert_expanded_str(expanded_str, latest_part, tools, buffer);
		return (EXPANDED);
	}
	else
	{
		while (special_char_list(latest_part->part[tools->i]) == 0
				&& latest_part->part[tools->i] != ' ' && latest_part->part[tools->i] != '\0')
			tools->i++;
	}
	try_build_expanded_str(tools, latest_part, &expanded_str, buffer);
	if (try_env_expand_to_lex_nodes(tools, expanded_str, latest_part, str_part_lst, buffer) == EXPANDED)
		return (EXPANDED);
	// try_env_expand_to_words_in_quotes(tools, expanded_str, latest_part, str_part_lst, buffer);
	return (build_expanded_into_latest_strpart(tools, latest_part, &expanded_str, buffer));
}
//printf("compare str %s, i %d, len %d, start %d\n", compare_key, *i, len, start);
//printf("start %s\n", &latest_part->part[tools->i]);