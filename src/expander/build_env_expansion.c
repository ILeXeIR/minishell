/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_env_expansion.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 20:59:20 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/23 12:07:09 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

/**
 * tries to insert expanded str into 
 * 
 * if expanded_str was empty, ?????
*/
t_expand_code	build_expanded_into_latest_strpart(t_insert_expand_tools *tools,
	t_quotes_part *latest_part, char **expanded_str, t_buffer *buffer)
{
	if ((*expanded_str)[0] != '\0')
	{
		insert_expanded_str_into_latest_part(*expanded_str,
			latest_part, tools, buffer);
		tools->i = tools->start;
		latest_part->built_expanded_into_latest_strpart = TRUE;
	}
	else
	{
		ft_strcpy(&latest_part->part[tools->start - 1],
			&latest_part->part[tools->i]);
		tools->i = tools->start - 1;
		free(*expanded_str);
		return (NOT_EXPANDED);
	}
	return (EXPANDED);
}

void	build_empty_str(char **expanded_str, t_buffer *buffer)
{
	char	*found_str;

	found_str = "";
	*expanded_str = ft_strdup(found_str);
	if (!*expanded_str)
		clean_and_exit(MALLOC_ERROR, buffer);
}

/**
 * if len after '$' == 0, create build empty string
 * 
*/
void	try_build_expanded_str(t_insert_expand_tools *tools,
	t_quotes_part *latest_part, char **expanded_str, t_buffer *buffer)
{
	char	*compare_key;
	char	*found_str;

	tools->len = tools->i - tools->start;
	if (tools->len == 0)
	{
		build_empty_str(expanded_str, buffer);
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
 * 
 * 
 * right now the basis of lexer works with strparts
 * parsing the quotes and nonqoutes consequtively, but these parts
 * get expanded parsed Dynamicly if neccecary
 * ______________________________________________________
 * Dynamicly
 * ______________________________________________________
 * if the $var gets expanded into multiple words.
 * this is the eetl(env expand to lexes)
 * 
 * could be added to a previous lex(first part)
 * a new lex created
 * 
 * After the expansion the following new strparts will also
 * still be following the dynamic way.
 * for instance; joining strpart to latest env expanded lex:
 * $var ="hi hello"
 * minishell>echo $var"cool"
 * lexes: <echo> <hi> <hellocool>
 *
 * ______________________________________________________
 * Staticly
 * ______________________________________________________
 * if dynamic expanding is not neccecary the parts will be joined
 * together after the loop (' ' encounterd or end or token)
 * this is the staticly joined way.
 * 
 * simple $var expansion is also with staticly
 * 
 * 
 */
int	build_expanded_part(t_parameter_pts_holder *p,
	t_quotes_part *latest_part)
{
	char	*expanded_str;

	p->tools->i++;
	p->tools->start = p->tools->i;
	if (latest_part->part[p->tools->i] == '?')
	{
		p->tools->len = 1;
		expand_errno_case(&expanded_str, p->tools, p->buffer);
		insert_expanded_str_into_latest_part(expanded_str,
			latest_part, p->tools, p->buffer);
		return (EXPANDED);
	}
	else
	{
		while (special_char_list(latest_part->part[p->tools->i]) == 0
			&& latest_part->part[p->tools->i] != ' '
			&& latest_part->part[p->tools->i] != '\0')
			p->tools->i++;
	}
	try_build_expanded_str(p->tools, latest_part, &expanded_str, p->buffer);
	if (try_env_expand_to_lex_nodes(p, expanded_str, latest_part) == EXPANDED)
		return (EXPANDED);
	return (build_expanded_into_latest_strpart(p->tools,
			latest_part, &expanded_str, p->buffer));
}
//printf("compare str %s, i %d, len %d, start %d\n"
// , compare_key, *i, len, start);
//printf("start %s\n", &latest_part->part[tools->i]);