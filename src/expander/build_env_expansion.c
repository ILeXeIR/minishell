/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_env_expansion.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 20:59:20 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/25 15:16:58 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

/**
 * tries to insert expanded str into 
 * 
 * if expanded_str was empty, ?????
*/
t_expand_code	build_expanded_into_latest_strpart(t_parameter_pts_holder *p,
	t_insert_expand_tools *tools,
	t_quotes_part *latest_part, char **expanded_str, t_buffer *buffer)
{
	// if (latest_part->built_expanded_into_latest_strpart == TRUE)
	// {
	// 	strpart_lstadd_back(&latest_part, strpart_lstnew(*expanded_str, NOQUOTES, buffer));
	// 	tools->i = tools->start;//choose start for remaining carefully
	// 	latest_part->built_expanded_into_latest_strpart = TRUE;
	// 	print_strparts(latest_part);
	// }
	if ((*expanded_str)[0] != '\0')
	{
		insert_expanded_str_into_latest_part(*expanded_str,
			latest_part, tools, buffer);
		tools->i = tools->start; // +
		latest_part->built_expanded_into_latest_strpart = TRUE;
		if (latest_part->type != NOQUOTES)
			return (EXPANDED);

		// printf("%s cutoff point\n", &latest_part->part[ft_strlen(*expanded_str) + tools->start - 1]);
		// printf("%s strpart\n", &latest_part->part[0]);
		// tools->cutoff_next_env_part_i = ft_strlen(*expanded_str) + tools->start - 1;
		// build_remaining_env_part(expanded_str)
		int	i;
		int	cutoff_new_env;
	
		i = 0;
		cutoff_new_env = -1;
		while (latest_part->part[i] != '\0')
		{
			if (latest_part->part[i] == '$' &&
				(latest_part->part[i + 1] != ' ' || latest_part->part[i + 1] != '\t'))
				{
					cutoff_new_env = i;
					break;
				}
			i++;
		}
		if (cutoff_new_env != -1)
		{
			int		len = ft_strlen(latest_part->part) - cutoff_new_env;

			printf("len %d\n", len);
			p->remaining_new_env = ft_substr(latest_part->part, cutoff_new_env, len);
			trim_str(cutoff_new_env, latest_part->part);
			printf("remaining %s\n", p->remaining_new_env);
		}
		// strpart_lstadd_back(&latest_part, strpart_lstnew(*expanded_str, NOQUOTES, buffer));
		print_strparts(latest_part);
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
	printf("expanded %s\n", *expanded_str);
}

void	handle_remaining_str_last(t_insert_expand_tools	*tools, t_parameter_pts_holder *p,
	t_quotes_part **str_part_lst, t_buffer *buffer)
{
	int		total_len;
	int		new_start;
	int		new_len;

	printf("remaining %s\n", p->remaining_new_env);
	// total_len = ft_strlen(original_whole_str);
	// new_start = tools->start + tools->len;
	// new_len = total_len - new_start;
	// remaining_strpart = ft_substr(original_whole_str, new_start, new_len);
	if (!p->remaining_new_env)
		clean_and_exit(MALLOC_ERROR, buffer);
	strpart_lstadd_back(str_part_lst,
		strpart_lstnew(ft_strdup(p->remaining_new_env), NOQUOTES, buffer));
	strpart_lstlast(*str_part_lst)->shifted_due_to_env_lex_expand = TRUE;
	tools->i = 0;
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

	if (latest_part->part[++p->tools->i] == '\0')
		return (NOT_EXPANDED);
	// printf("test %d\n", latest_part->part[p->tools->i]);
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
	if (build_expanded_into_latest_strpart(p, p->tools,
			latest_part, &expanded_str, p->buffer) == NOT_EXPANDED)
		return (NOT_EXPANDED);
	p->expanded_str = ft_strdup(strpart_lstlast(latest_part)->part);
	try_env_expand_to_lex_nodes(p, latest_part);
	free(p->expanded_str);
	if (p->remaining_new_env != NULL)
	{
		handle_remaining_str_last(p->tools, p, p->str_part_lst, p->buffer);
		free(p->remaining_new_env);
		p->remaining_new_env = NULL;
	}
	//add leftover $PWD to stpartlst
	return (EXPANDED);

}
//printf("compare str %s, i %d, len %d, start %d\n"
// , compare_key, *i, len, start);
//printf("start %s\n", &latest_part->part[tools->i]);