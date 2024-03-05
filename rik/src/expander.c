/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 13:26:29 by rverhoev          #+#    #+#             */
/*   Updated: 2024/03/05 15:57:39 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

#define EXTRA_SIZE_FOR_SPACE 1
#define EXTRA_SIZE_FOR_TERMINATOR 1

extern int	g_signal;

static void	insert_expanded_str(char	*expanded_str, t_quotes_part	*latest_part, int len, int start, int i)
{
	char	*new_str;

	new_str = malloc(sizeof(char) * ((ft_strlen(expanded_str)) + ft_strlen(latest_part->part) + EXTRA_SIZE_FOR_TERMINATOR - len));
	ft_strlcpy(new_str, &latest_part->part[0], start);
	ft_strcat(new_str, expanded_str);
	ft_strcat(new_str, &latest_part->part[i]);
	free(latest_part->part);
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
	*expanded_str = ft_itoa(g_signal);
}


static char *retrieve_env_key(int *i, t_quotes_part	*latest_part, t_buffer *buffer, int *len, int *start)
{
	char	*compare_key;
	char	*expanded_str;

	while (special_char_list(latest_part->part[(*i)]) == 0 && latest_part->part[(*i)] != '\0')
		(*i)++;
	*len = (*i) - *start;
	compare_key = ft_substr(latest_part->part, *start, *len);
	if (compare_key == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	expanded_str = get_env_value(buffer, compare_key);
	free(compare_key);
	compare_key = NULL;
	return (expanded_str);
}

static void	build_expanded_part(int *i, t_quotes_part	*latest_part, t_buffer *buffer)
{
	int		start;
	int		len;
	char	*expanded_str;

	(*i)++;
	start = (*i);
	if (latest_part->part[(*i)] == '?')
	{
		len = 1;
		expand_errno_case(&expanded_str, i, buffer);
		insert_expanded_str(expanded_str, latest_part, len, start, *i);
		return ;
	}
	// add to existing lexer first word
	expanded_str = retrieve_env_key(&i, latest_part, buffer, &len, &start);
	if (expanded_str[0] == '\0')
	{
		ft_strcpy(&latest_part->part[start - 1], &latest_part->part[*i]);
		*i = start - 1;
		return ;
	}

	// add first word of expanded to existing lex
	int		j = 0;
	char	*str_part_addition;

	while (expanded_str[j] != '\0' && expanded_str[j] != ' ')
		j++;

	str_part_addition = ft_substr(expanded_str, 0, j);
	insert_expanded_str(str_part_addition, latest_part, len, start, *i);
	free(str_part_addition);

	if (expanded_str[j] == '\0')
		return ;
	(*i)++;
	// start = (*i);
	//loop again in case of ' ' in env var.
	j++;
	while (expanded_str[j] != '\0')
	{
		start = j;
		while (expanded_str[j] != ' ' && expanded_str[j] != '\0')
			j++;
		len = j - start;
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_substr(expanded_str, start, len), NOQUOTES));
	}

	// add other
	if (expanded_str[])
}
// printf("compare str %s, i %d, len %d, start %d\n", compare_key, *i, len, start);
// printf("start %s\n", &latest_part->part[(*i)]);

void	expand_home(int *i, t_quotes_part	*latest_part, t_buffer *buffer)
{
	char	*expanded_str;
	int		start;
	int		len;

	(*i)++;
	start = (*i);
	if (!(latest_part->part[*i] == '/'
		|| latest_part->part[*i] == ':'
		|| latest_part->part[*i] == '+'
		|| latest_part->part[*i] == '-'
		|| latest_part->part[*i] == '\0'
		|| latest_part->part[*i] == ';'))
		return;
	if (latest_part->part[*i] == ';')
		(*i)++;
	if (latest_part->part[*i] != '\0')
		if (latest_part->part[*i + 1] == '+' || latest_part->part[*i + 1] == '-')
			return;
	len = (*i) - start;
	expanded_str = get_env_value(buffer, "HOME");
	if (expanded_str == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	if (*expanded_str == '\0') // in real bash, it still looks up home directory from somewhere like /etc/passwd
	{
		printf("cd: HOME not set\n");
		return ;
	}
	insert_expanded_str(expanded_str, latest_part, len, start, *i);
}

void	try_expander(t_quotes_part **str_part_lst, t_buffer *buffer, t_lexer *lex_node)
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
		if (latest_part->part[i] == '~')
		{
			expand_home(&i, latest_part, buffer);
		}
		else if (latest_part->part[i] == '$')
		{
			build_expanded_part(&i, latest_part, buffer, lex_node);
 		}
		else
			i++;
		// latest_part = strpart_lstlast(*str_part_lst);
	}
}