/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 13:26:29 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/06 12:53:35 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

#define EXTRA_SIZE_FOR_SPACE 1
#define EXTRA_SIZE_FOR_TERMINATOR 1

extern int	g_signal;

typedef struct s_insert_expand_tools
{
	int len;
	int start;
	int *i_ptr;
} t_insert_expand_tools;

int			check_char_after_dollar(char chr);


/**
 * using tools indexes to place correctly in original str
 * example: strpart = aa$PWD
 * expander started parsing at $
 * aa remains
 * and so expanded($PWD) comes at tools->i
 * '$PWD' text lenght is subtracted from total lenght
 * 
 * 
*/
static void	insert_expanded_str(char	*expanded_str, t_quotes_part	*latest_part, t_insert_expand_tools	*tools, t_buffer *buffer)
{
	char	*new_str;
	int		len;
	int		i;

	len = ((ft_strlen(expanded_str)) + ft_strlen(latest_part->part) + EXTRA_SIZE_FOR_TERMINATOR - tools->len);
	new_str = malloc(sizeof(char) * len);
	if (!new_str)
		clean_and_exit(MALLOC_ERROR, buffer);
	i = 0;
	while (i < len)
		new_str[i++] = '\0';
	ft_strlcpy(new_str, &latest_part->part[0], tools->start);
	ft_strcat(new_str, expanded_str);
	ft_strcat(new_str, &latest_part->part[*tools->i_ptr]);
	free(latest_part->part);
	free(expanded_str);
	latest_part->part = new_str;
}
// printf("expanded str %s %s %d\n", expanded_str, new_str, len);

int	special_char_list(char check_char)
{
	if ((check_char >= ' ' && check_char <= '/')
		|| (check_char >= 91 && check_char <= 96)
		|| (check_char >= '{' && check_char <= '~')
		|| (check_char >= ':' && check_char <= '@'))
		return (1);
	return (0);
}

static void	expand_errno_case(char	**expanded_str, int *i, t_buffer *buffer)
{
	(*i)++;
	*expanded_str = ft_itoa(buffer->exit_status);
	if (!*expanded_str)
		clean_and_exit(MALLOC_ERROR, buffer);
}

#define SKIP_SPACE_CHAR 1

/**
 * first expanded lex:
 * if only 1 strpart? replace it
 * 
 * if multiple previous strpart, concat it and lexnew
 * 
 * 
*/
static int	try_env_expand_to_lex_nodes(t_insert_expand_tools	*tools, char	*expanded_str, t_quotes_part	*latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	int	expand_lexes_cnt;
	int i;
	int	start;
	int	len;

	(void)tools;
	(void)latest_part;
	expand_lexes_cnt = 0;
	i = 0;
	while (expanded_str[i] != '\0')
	{
		if (expanded_str[i] == ' ')
			expand_lexes_cnt++;
		i++;
	}
	if (expand_lexes_cnt == 0)
		return (NOT_EXPANDED);
	printf("env lex expanding\n");
	i = 0;
	int	building_lex_i;

	building_lex_i = 0;
	while (building_lex_i <= expand_lexes_cnt)
	{
		start = i;
		while (expanded_str[i] != ' ' && expanded_str[i] != '\0')
			i++;
		len = i - start;
		if (building_lex_i == 0)
		{
			// char	*tmp_latest_str = ft_strdup(latest_part->part); // case of multiple $var$var$var"aaa" still ?
			// if (strpart_lst_size(*str_part_lst) == 1)
			// {
			// }
			char	*expanded_substr = ft_substr(expanded_str, start ,len);
			char	*original_strpart = ft_strdup(latest_part->part);

			//trim off last part
			latest_part->part[tools->start + tools->len] = '\0';

			insert_expanded_str(expanded_substr, latest_part, tools, buffer);
			// expand_str(&lex_lstlast(buffer->lexer_list)->word, expanded_substr, buffer);
			// latest_part->next = adding restant of old str to parse and expand next time?
	
			// if (scan_and_try_wildcard(latest_part->part, buffer, FALSE) != MATCHING)???
			lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_strdup(latest_part->part), WORD, buffer));
			lex_lstlast(buffer->lexer_list)->expanded_from_env = TRUE;

			//make expander loop have str_part_str resume correctly
			int		total_len = ft_strlen(original_strpart);
			int		new_start = tools->start + tools->len;
			int		new_len = total_len - new_start;
			char	*remaining_strpart = ft_substr(original_strpart, new_start, new_len);
			printf("remaining %s\n", remaining_strpart);
			if (remaining_strpart != NULL)
			{
				strpart_lstadd_back(str_part_lst, strpart_lstnew(remaining_strpart, NOQUOTES, buffer));
				*tools->i_ptr = 0;
				strpart_lstlast(*str_part_lst)->shifted_due_to_env_lex_expand = TRUE;
			}
		}
		else
		{
			char	*expanded_substr = ft_substr(expanded_str, start ,len);
			// printf("str %s, %d, %d\n", expanded_substr, start, len);

			if (scan_and_try_wildcard(expanded_substr, buffer, FALSE) != MATCHING)
				lex_lstadd_back(&buffer->lexer_list, lex_lstnew(expanded_substr, WORD, buffer));
			lex_lstlast(buffer->lexer_list)->expanded_from_env = TRUE;
		}
		building_lex_i++;
		i += SKIP_SPACE_CHAR;
	}
	i = 0;
	start = 0;
	return (EXPANDED);
}

static t_expand_code	build_expanded_part(int *i, t_quotes_part	*latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	char					*expanded_str;
	char					*compare_key;
	t_insert_expand_tools	tools;

	tools.i_ptr = i;
	(*i)++;
	tools.start = (*i);
	if (latest_part->part[(*i)] == '?')
	{
		tools.len = 1;
		expand_errno_case(&expanded_str, i, buffer);
		insert_expanded_str(expanded_str, latest_part, &tools, buffer);
		return (EXPANDED);
	}
	else
	{
		while (special_char_list(latest_part->part[(*i)]) == 0 && latest_part->part[(*i)] != ' ' && latest_part->part[(*i)] != '\0')
			(*i)++;
	}
	{
		tools.len = (*i) - tools.start;
		compare_key = ft_substr(latest_part->part, tools.start, tools.len);
		if (!compare_key)
			clean_and_exit(MALLOC_ERROR, buffer);
		expanded_str = ft_strdup(get_env_value(buffer->env_list, compare_key, NULL));
		if (!expanded_str)
			clean_and_exit(MALLOC_ERROR, buffer);
		free(compare_key);
		compare_key = NULL;
		if (try_env_expand_to_lex_nodes(&tools, expanded_str, latest_part, str_part_lst, buffer) == EXPANDED)
			return (EXPANDED);
	}
	if (expanded_str[0] != '\0')
		insert_expanded_str(expanded_str, latest_part, &tools, buffer);
	else
	{
		// is expanded_str still malloced?
		ft_strcpy(&latest_part->part[tools.start - 1], &latest_part->part[*i]);
		*i = tools.start - 1;
		return (NOT_EXPANDED);
	}
	return (EXPANDED);
}
// printf("compare str %s, i %d, len %d, start %d\n", compare_key, *i, len, start);
// printf("start %s\n", &latest_part->part[(*i)]);

typedef enum e_expand_parse_code
{
	DONT_EXPAND_ALL,
	DONT_EXPAND_ENV,
	DO_EXPAND
} t_expand_parse_code;

/**
 * shift i in case of ';'. In order to exclude it in expander
 * don't actually have to handle this
 * in case of syntax error????
*/
static int	check_after_home_char_for_home_expand(int *i, t_quotes_part	*latest_part, t_buffer *buffer)
{
	(void)buffer;
	if (!(latest_part->part[*i] == '/'
		|| latest_part->part[*i] == ':'
		|| latest_part->part[*i] == '\0'
		|| latest_part->part[*i] == ';'))
		return (DONT_EXPAND_ALL);
	if (latest_part->part[*i] == ';')
		(*i)++;
	// if (latest_part->part[*i] == ';')
	// {
	// 	buffer->exit_status = 2;
	// 	return (SYNTAX_ERROR);
	// }
	return (DO_EXPAND);
}

/**
 * handle own way oppose to bash:
 * ';'
*/
static int	check_after_home_char_before_env_case(int i, t_quotes_part	*latest_part)
{
	if (latest_part->part[i] == ':'
		|| latest_part->part[i] == ';')
		return (DONT_EXPAND_ENV);
	// if (latest_part->part[*i] == ';')
	// 	return (SYNTAX_ERROR);
	return (DO_EXPAND);
}

void	expand_home(int *i, t_quotes_part	*latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	char					*expanded_str;
	t_insert_expand_tools	tools;

	tools.i_ptr = i;
	(*i)++;
	tools.start = (*i);
	if (check_after_home_char_for_home_expand(i, latest_part, buffer) == DONT_EXPAND_ALL)
		return ;
	tools.len = (*i) - tools.start;
	if (latest_part->part[*i] == '$' && check_after_home_char_before_env_case(*i - 1, latest_part) != DONT_EXPAND_ENV)
	{
		if (check_char_after_dollar(latest_part->part[*i + 1]) == DONT_EXPAND_ALL)
			return;
		if (build_expanded_part(i, latest_part, str_part_lst, buffer) == NOT_EXPANDED)
			return;
	}
	expanded_str = ft_strdup(get_home_path(buffer));
	if (expanded_str == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	if (*expanded_str == '\0')
	{
		printf("cd: HOME not set\n");
		return ;
	}
	insert_expanded_str(expanded_str, latest_part, &tools, buffer);
}

int		check_char_after_dollar(char chr)
{
	if (chr == '}' || chr == '\0' || chr == '{' || chr == '~'
		|| chr == '\'' || chr == '.' || chr == ','
		|| chr == ';' || chr == ':'
		|| chr == '[' || chr == ']'
		|| chr == '+' || chr == '='
		|| chr == '`')
		return (DONT_EXPAND_ALL);
	return (DO_EXPAND);
}

/**
 * env expanded lex;
 * in the env expander eventually, when it expands into new lexes,
 * the first expanded part of env str is remained on last lex,
 * after a ' ' an new lex is made, the str of this is cut off of previous last lex.
*/
void	try_expander(t_quotes_part **str_part_lst, t_buffer *buffer)
{
	t_quotes_part	*latest_part;
	int				i;

	if (*str_part_lst == NULL)
		return ;
	latest_part = strpart_lstlast(*str_part_lst);
	if (latest_part == NULL)
		return ;
	if (latest_part->type == SINGLE_QUOTE)
		return ;
	i = 0;
	while (latest_part->part[i] != '\0')
	{
		printf("char %s\n", &latest_part->part[i]);
		if (latest_part->part[i] == '~' && i == 0 && latest_part->type == NOQUOTES)
		{
			expand_home(&i, latest_part, str_part_lst, buffer);
		}
		else if (latest_part->part[i] == '$' && check_char_after_dollar(latest_part->part[i + 1]) == DO_EXPAND)
		{
			build_expanded_part(&i, latest_part, str_part_lst, buffer);
 		}
		else
			i++;
		latest_part = strpart_lstlast(*str_part_lst);
		printf("%d i,  %s \n", i, latest_part->part);
	}
}
