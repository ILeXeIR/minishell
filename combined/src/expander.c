/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 13:26:29 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/05 08:42:10 by rikverhoeve      ###   ########.fr       */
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

static int 				try_expand_to_lex_nodes(t_insert_expand_tools	*tools, char	*expanded_str, t_quotes_part	*latest_part, t_buffer *buffer)
{
	int	check_bool;
	int i;

	check_bool = FALSE;
	i = 0;
	while (expanded_str[i] != '\0')
	{
		if (expanded_str[i] == ' ')
			check_bool = TRUE;
		i++;
	}
	char *tmp_latest_str = ft_strdup(latest_part->part);
	latest_part->part = ft_strjoin_v2(tmp_latest_str, ft_substr(expanded_str))
	ft_substr()
	if (scan_and_try_wildcard(total_str, buffer) != MATCHING)
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_strdup(total_str), WORD, buffer));
}

static t_expand_code	build_expanded_part(int *i, t_quotes_part	*latest_part, t_buffer *buffer)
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
		try_expand_to_lex_nodes(&tools, expanded_str, latest_part, buffer);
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

void	expand_home(int *i, t_quotes_part	*latest_part, t_buffer *buffer)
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
		if (build_expanded_part(i, latest_part, buffer) == NOT_EXPANDED)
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
		if (latest_part->part[i] == '~' && i == 0 && latest_part->type == NOQUOTES)
		{
			expand_home(&i, latest_part, buffer);
		}
		else if (latest_part->part[i] == '$' && check_char_after_dollar(latest_part->part[i + 1]) == DO_EXPAND)
		{
			build_expanded_part(&i, latest_part, buffer);
 		}
		else
			i++;
	}
}
