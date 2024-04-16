/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   expander.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: rikverhoeven <rikverhoeven@student.42.f      +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/21 13:26:29 by rverhoev      #+#    #+#                 */
/*   Updated: 2024/04/16 20:47:01 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

#define EXTRA_SIZE_FOR_SPACE 1
#define EXTRA_SIZE_FOR_TERMINATOR 1

extern int g_signal;

int check_char_after_dollar(char chr);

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
void insert_expanded_str(char *expanded_str, t_quotes_part *latest_part, t_insert_expand_tools *tools, t_buffer *buffer)
{
	char *new_str;
	int len;
	int i;

	len = ((ft_strlen(expanded_str)) + ft_strlen(latest_part->part) + EXTRA_SIZE_FOR_TERMINATOR - tools->len);
	new_str = malloc(sizeof(char) * len);
	if (!new_str)
		clean_and_exit(MALLOC_ERROR, buffer);
	i = 0;
	while (i < len)
		new_str[i++] = '\0';
	ft_strlcpy(new_str, &latest_part->part[0], tools->start);
	ft_strcat(new_str, expanded_str);
	ft_strcat(new_str, &latest_part->part[tools->i]);
	free(latest_part->part);
	free(expanded_str);
	latest_part->part = new_str;
}
// //printf("expanded str %s %s %d\n", expanded_str, new_str, len);

/**
 * $(adf)   ->   into command "adf"
 * something for lexer?
 *
 *
 *  $)adf     -> unexpected token
 * 	#
 * 	@
 *
 * 	${adf -> input prompt
 * 	/
 * 	$%adf ->  keep as is   $%adf
 * 	:
 * 	.
 * 	}
 *
 *  implement own logic also because mimicing bash is not necceracy
 */
int special_char_list(char check_char)
{
	if ((check_char >= ' ' && check_char <= '/') || (check_char >= '[' && check_char <= '`') || (check_char >= '{' && check_char <= '~') || (check_char >= ':' && check_char <= '@'))
		return (1);
	return (0);
}

static void expand_errno_case(char **expanded_str, t_insert_expand_tools *tools, t_buffer *buffer)
{
	tools->i++;
	*expanded_str = ft_itoa(buffer->exit_status_saved);
	if (!*expanded_str)
		clean_and_exit(MALLOC_ERROR, buffer);
}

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

static t_expand_code insert_expanded_into_strpart(t_insert_expand_tools *tools, t_quotes_part *latest_part, char **expanded_str, t_buffer *buffer)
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
 * insert expanded str into strpart
 *
 * unless found a multiple word variable
 */
static t_expand_code build_expanded_part(t_insert_expand_tools *tools, t_quotes_part *latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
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
	return (insert_expanded_into_strpart(tools, latest_part, &expanded_str, buffer));
}
// //printf("compare str %s, i %d, len %d, start %d\n", compare_key, *i, len, start);
// //printf("start %s\n", &latest_part->part[tools->i]);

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
static int check_after_home_char_for_home_expand(t_insert_expand_tools *tools, t_quotes_part *latest_part, t_buffer *buffer)
{
	(void)buffer;
	if (!(latest_part->part[tools->i] == '/' || latest_part->part[tools->i] == ':' || latest_part->part[tools->i] == '\0' || latest_part->part[tools->i] == ';'))
		return (DONT_EXPAND_ALL);
	if (latest_part->part[tools->i] == ';')
		tools->i++;
	// if (latest_part->part[tools->i] == ';')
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
static int check_after_home_char_before_env_case(int i, t_quotes_part *latest_part)
{
	if (latest_part->part[i] == ':' || latest_part->part[i] == ';')
		return (DONT_EXPAND_ENV);
	// if (latest_part->part[tools->i] == ';')
	// 	return (SYNTAX_ERROR);
	return (DO_EXPAND);
}

void expand_home(t_insert_expand_tools *tools, t_quotes_part *latest_part, t_quotes_part **str_part_lst, t_buffer *buffer)
{
	char *expanded_str;

	tools->i++;
	tools->start = tools->i;
	if (check_after_home_char_for_home_expand(tools, latest_part, buffer) == DONT_EXPAND_ALL)
		return;
	tools->len = tools->i - tools->start;
	if (latest_part->part[tools->i] == '$' && check_after_home_char_before_env_case(tools->i - 1, latest_part) != DONT_EXPAND_ENV)
	{
		if (check_char_after_dollar(latest_part->part[tools->i + 1]) == DONT_EXPAND_ALL)
			return;
		if (build_expanded_part(tools, latest_part, str_part_lst, buffer) == NOT_EXPANDED)
			return;
	}
	expanded_str = ft_strdup(get_home_path(buffer));
	if (expanded_str == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	if (*expanded_str == '\0')
	{
		// printf("cd: HOME not set\n");
		return;
	}
	insert_expanded_str(expanded_str, latest_part, tools, buffer);
}

int check_char_after_dollar(char chr)
{
	if (chr == '}' || chr == '{' || chr == '~' || chr == '\'' || chr == '.' || chr == ',' || chr == ';' || chr == ':' || chr == '[' || chr == ']' || chr == '+' || chr == '=' || chr == '`')
		return (DONT_EXPAND_ALL);
	return (DO_EXPAND);
}
// || chr == '('
void init_index_tools(t_insert_expand_tools *tools)
{
	tools->i = 0;
	tools->len = 0;
	tools->start = 0;
}

int	if_dollar_is_last_and_no_following_strparts(char *checking_strpart_point, char *line_point)
{
	if (*line_point == '\0' && *(checking_strpart_point + 1) == '\0')
	{
		return (TRUE);
	}
	return (FALSE);
}

/**
 * parses the last strpart and changes its str with expanded str if it finds a variable
 *
 * ~;
 * expands into home path
 *
 * $VAR;
 * expands to whatever content
 *
 * env expanded lex;
 * in the env expander eventually, when it expands into new lexes,
 * the first expanded part of env str is remained on last lex,
 * after a ' ' an new lex is made, the str of this is cut off of previous last lex.
 */
void try_expander(t_quotes_part **str_part_lst, t_buffer *buffer, char *line_point)
{
	t_quotes_part *latest_part;
	t_insert_expand_tools tools;

	init_index_tools(&tools);
	if (*str_part_lst == NULL)
		return;
	latest_part = strpart_lstlast(*str_part_lst);
	if (latest_part == NULL)
		return;
	if (latest_part->type == SINGLE_QUOTE)
		return;
	while (latest_part->part[tools.i] != '\0')
	{
		if (latest_part->part[tools.i] == '~' && tools.i == 0 && latest_part->type == NOQUOTES)
		{
			expand_home(&tools, latest_part, str_part_lst, buffer);
		}
		else if (latest_part->part[tools.i] == '$' && check_char_after_dollar(latest_part->part[tools.i + 1]) == DO_EXPAND
			&& latest_part->part[tools.i + 1] != ' ' && if_dollar_is_last_and_no_following_strparts(&latest_part->part[tools.i] ,line_point) == FALSE)
		{
			// printf("string %s\n", &latest_part->part[tools.i]);
			build_expanded_part(&tools, latest_part, str_part_lst, buffer);
			// printf("char %s\n", &latest_part->part[tools.i]);
		}
		else
			tools.i++;
		latest_part = strpart_lstlast(*str_part_lst);
		// printf("%d i,  %s \n", tools.i, latest_part->part);
	}
}
