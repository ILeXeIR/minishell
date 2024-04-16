/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:13:48 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/16 12:07:17 by rikverhoeve      ###   ########.fr       */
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
 * 
 * 
 * resetting last_lex->expanded_from_env to FALSE 
 * when done. so next round may make fresh new lexes(instead of concating strpart to last lex)
 * 
 * joining of strpart to last lex expanded lex:
 * check_last_lex_node_if_came_from_env()  strpart comes from new try_quotes
 * 
 * 
 * last_strpart_shifted_for_env_expanded()  strpart comes from old try_quotes
 * 
*/
static void	try_word(int *start, char *line, int	*i, t_buffer *buffer)
{
	t_quotes_part	*str_part_lst;

	str_part_lst = NULL;
	while (line[*i] != '\0')
	{
		if (ft_strchr(" <>|&()\t", line[*i]) != NULL || ft_strncmp(&line[*i], "&&", 2) == 0)
			break ;
		if (line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE)
			try_quotes_str(line, i, &str_part_lst, buffer);
		else
			try_noquotes_str(line, i, &str_part_lst, buffer);
		if (check_last_lex_node_if_came_from_env(buffer) == TRUE)
			join_latest_str_part_to_last_lex(str_part_lst, buffer);
		{
			try_expander(&str_part_lst, buffer, &line[*i]);
		}
		if (last_strpart_shifted_for_env_expanded(str_part_lst) == TRUE)
			join_latest_str_part_to_last_lex(str_part_lst, buffer);
		if (ft_strchr(" <>|()\t", line[*i]) != NULL || ft_strncmp(&line[*i], "&&", 2) == 0)
			break ;
	}
	if (*i > *start && check_last_lex_node_if_came_from_env(buffer) == FALSE)
		join_strparts_normally(str_part_lst, buffer);
	while (line[*i] == ' ' || line[*i] == '\t')
		(*i)++;
	if (buffer->lexer_list != NULL)
		lex_lstlast(buffer->lexer_list)->expanded_from_env = FALSE;
	clear_part_lst(str_part_lst);
}

static void	try_tokens(char *line, int	*i, t_buffer *buffer)
{
	// printf("\n line point: %s\n", &line[*i]);
	if (ft_strncmp(&line[*i], "<<", 2) == 0)
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, HEREDOC, buffer));
		*i += 2;
	}
	else if (ft_strncmp(&line[*i], ">>", 2) == 0)
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, APPEND, buffer));
		*i += 2;
	}
	else if (ft_strncmp(&line[*i], "&&", 2) == 0)
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, AND_OPERATOR, buffer));
		// printf("yes\n");
		*i += 2;
	}
	else if (line[*i] == '(')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, PARENTHESIS_BEGIN, buffer));
		// printf("found (\n");
		(*i)++;
	}
	else if (line[*i] == ')')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, PARENTHESIS_END, buffer));
		// printf("found )\n");
		(*i)++;
	}
	else if (ft_strncmp(&line[*i], "||", 2) == 0)
	{
		// printf("yes 2\n");
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, OR_OPERATOR, buffer));
		*i += 2;
	}
	else if (line[*i] == '<')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, IN, buffer));
		(*i)++;
	}
	else if (line[*i] == '>')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, OUT, buffer));
		(*i)++;
	}
	else if (line[*i] == '|')
	{
		lex_lstadd_back(&buffer->lexer_list, lex_lstnew(NULL, PIPE, buffer));
		(*i)++;
	}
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

/*
	puts either a token or a word into the next node
	handling newlines also needed??

	tabs:
	echo		aaa		   		
*/
int	lexer(char *line, t_buffer *buffer)
{
	int		len;
	int		i;
	int		start;

	if (check_non_printable(line) == TRUE)
		return (free(line), ERROR);
	buffer->lexer_list = NULL;
	i = 0;
	len = ft_strlen(line);
	while (i <= len)
	{
		start = i;
		// try_tokens(line, &i, buffer);
		try_word(&start, line, &i, buffer);
		try_tokens(line, &i, buffer);
		if (i == start)
			break ;
	}
	buffer->lex_ptrs = save_lex_ptrs(buffer->lexer_list, buffer);
	return (0);
}
// //printf("i %d, start %d.  %s\n", i, start, &line[i]);
// //printf("%s\n", &line[i]);

// what if adjecent tokens to word?:   echo test|ls>out
// unpack env variable into tokens if neccecary:  $CMD = echo test > out