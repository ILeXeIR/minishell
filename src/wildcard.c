/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/21 14:38:41 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/15 11:54:21 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

typedef	struct s_asterix_pattern
{
	char	*match_pre_asterix;
	char	*match_post_asterix;
	int		type;
} t_asterix_pattern;

void	determine_current_pattern(char *wildcard_str, t_asterix_pattern *pattern, t_buffer *buffer)
{
	int	start;
	int	len;
	int	i;

	pattern->match_post_asterix = NULL;
	pattern->match_pre_asterix = NULL;
	i = 0;
	if (wildcard_str[i] == '\'')
	{
		pattern->type = ABSOLUTE_DIRECTORY_PATTERN;
		return ;
	}
	pattern->type = ONLY_CURRENT_DIRECTORY_PATTERN;
	while (wildcard_str[i] != '*' && wildcard_str[i] != '\0')
		(i)++;
	len = i - 0;
	if (len == 0)
		pattern->match_pre_asterix = NULL;
	else
	pattern->match_pre_asterix = ft_substr(wildcard_str, 0, len);
	if (!pattern->match_pre_asterix && len != 0)
		clean_and_exit(MALLOC_ERROR, buffer);
	while (wildcard_str[i] == '*')
		(i)++;
	start = i;
	while (wildcard_str[i] != '\0' && wildcard_str[i] != '\'')
		(i)++;
	len = i - start;
	if (wildcard_str[i] == '\'')
	{
		pattern->type = MULTI_DIRECTORY_PATTERN;
		(i)++;
	}
	pattern->match_post_asterix = ft_substr(wildcard_str, start, len);
	if (!pattern->match_post_asterix && len != 0)
	{
		free(pattern->match_pre_asterix);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
}

int	scan_post_asterix(int	start, t_quotes_part	*ls_current, t_asterix_pattern	*pattern)
{
	int	i;

	if (pattern->match_post_asterix != NULL)
	{
		i = 0;
		while (ls_current->part[start + i] == pattern->match_post_asterix[i] && ls_current->part[start + i] != '\0')
			i++;
		if (pattern->match_post_asterix[i] == '\0' && ls_current->part[start + i] == '\0')
			return (MATCHING);
		return (NOT_MATCHING);
	}
	return (MATCHING);
}
// printf("scan; %s----%s \t", &ls_current->part[start + i], &pattern->match_post_asterix[i]);

int	scan_pre_asterix(int	start, t_quotes_part	*ls_current, t_asterix_pattern	*pattern)
{
	int	i;

	if (pattern->match_pre_asterix != NULL)
	{
		i = 0;
		while (ls_current->part[start + i] == pattern->match_pre_asterix[i] && ls_current->part[start + i] != '\0')
			i++;
		if (pattern->match_pre_asterix[i] == '\0')
			return (MATCHING);
		return (NOT_MATCHING);
	}
	return (MATCHING);
}

int	linked_list_size(t_quotes_part	*node)
{
	int	size;

	if (node == NULL)
		return (0);
	size = 1;
	// printf("_______________\n");
	while (node != NULL)
	{
		// printf("%p, %s\n", node, node->part);
		node = node->next;
		size++;
	}
	// printf("_______________\n");
	return (size);
}

t_quotes_part	*swap(t_quotes_part *p1, t_quotes_part *p2)
{
	t_quotes_part	*tmp;

	tmp = p2->next;
	p2->next = p1;
	p1->next = tmp;
	return (p2);
}

#define A_IS_SMALLER 0
#define A_IS_BIGGER 1

int	alpha_compare(unsigned char value_A, unsigned char value_B)
{
	if ((value_A >= 'A' && value_A <= 'Z') && (value_B >= 'a' && value_B <= 'z'))
	{
		value_A += 32;
		if (value_A == value_B)
			return (A_IS_SMALLER);
	}
	else if ((value_A >= 'a' && value_A <= 'z') && (value_B >= 'A' && value_B <= 'Z'))
	{
		value_B += 32;
		if (value_A == value_B)
			return (A_IS_BIGGER);
	}
	if (value_A > value_B)
		return (A_IS_BIGGER);
	else
		return (A_IS_SMALLER);
}

/**
 * Bubble sort:
 * moves head_placeholder along the list (size - 2) amount of times
 * swap if neccecary
 * reset head_placehodler to actual list head and repeat process
*/
void sort_linked_list_alphabetical(t_quotes_part	**content_list)
{
	t_quotes_part	**head_placeholder;
	const int		size = linked_list_size(*content_list);
	int				i;
	int				j;

	i = 0;
	while (i < size - 1)
	{
		head_placeholder = content_list;
		j = 0;
		while (j < size - 2)
		{
			if (alpha_compare((*head_placeholder)->part[0],
				(*head_placeholder)->next->part[0]) == A_IS_BIGGER)
			{
				t_quotes_part *p1 = *head_placeholder;
				t_quotes_part *p2 = p1->next;
				*head_placeholder = swap(p1, p2);
			}
			j++;
			head_placeholder = &(*head_placeholder)->next;
		}
		i++;
	}
}
// printf("p1 = %p, %s\n", p1, p1->part);
// printf("p2 = %p, %s\n", p2, p2->part);

int	check_for_hidden_content(char *name)
{
	if (name[0] == '.')
		return (1);
	return (0);
}

/**
 * read content of current directory and store it in linkedlist
 * sort list in alphabetical order
*/
void	read_current_directory_into_list(t_quotes_part	**content_list, t_buffer *buffer)
{
	char			*current_dir_of_process;
	struct dirent	*dir_data;
	DIR				*dir_stream;

	current_dir_of_process = (char *)malloc(sizeof(char) * PATH_MAX);
	if (!current_dir_of_process)
		clean_and_exit(MALLOC_ERROR, buffer);
	getcwd(current_dir_of_process, PATH_MAX);
	if (!current_dir_of_process)
		clean_and_exit(FUNC_ERROR, buffer);
	dir_stream = opendir(current_dir_of_process);
	dir_data = readdir(dir_stream);
	while (dir_data)
	{
		if (check_for_hidden_content(dir_data->d_name) != 1)
		{
			char	*new_str;

			new_str = ft_strdup(dir_data->d_name);
			if (!new_str)
				clean_and_exit(MALLOC_ERROR, buffer);
			strpart_lstadd_back(content_list, strpart_lstnew(new_str, 0, buffer));
		}
		dir_data = readdir(dir_stream);
	}
	sort_linked_list_alphabetical(content_list);
	closedir(dir_stream);
	free(current_dir_of_process);
}

t_wildcard_code	check_for_matching(t_quotes_part	*current_ls_node, t_asterix_pattern	*pattern)
{
	int	i;

	i = 0;
	// printf("\npre: %p\t", pattern->match_pre_asterix);
	// printf("part %p \t", current_ls_node->part);
	if (scan_pre_asterix(0, current_ls_node, pattern) != MATCHING)
		return (NOT_MATCHING);
	while (current_ls_node->part[i] != '\0')
	{
		// printf("post: %p\t", pattern->match_post_asterix);
		if (scan_post_asterix(i, current_ls_node, pattern) == MATCHING)
			return (MATCHING);
		i++;
	}
	return (NOT_MATCHING);
}

/**
 * in case str came from the latest lex(not a strpart_node), that lex's word must be replaced 
 * the the resulting match str(from ls_node). Only the first ls_node
*/
t_wildcard_code	store_matching_list_in_str(t_asterix_pattern	 *pattern
				, t_quotes_part		**content_list, t_buffer *buffer, t_bool str_is_from_a_lex)
{
	t_quotes_part	*current_ls_node;
	t_wildcard_code	matching_status;
	int				i;

	i = 0;
	matching_status = NOT_MATCHING;
	current_ls_node = *content_list;
	while (current_ls_node != NULL)
	{
		// printf("check\n");

		if (check_for_matching(current_ls_node, pattern) == MATCHING)
		{
			// printf("adding\n");
			if (i == 0 && str_is_from_a_lex == TRUE)
			{
				// printf("adding\n");
				lex_lstlast(buffer->lexer_list)->word = ft_strdup(current_ls_node->part);
				if (lex_lstlast(buffer->lexer_list)->word == NULL)
					clean_and_exit(MALLOC_ERROR, buffer);
			}
			else
			{
				// printf("adding\n");
				lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_strdup(current_ls_node->part), WORD, buffer));
			}
			matching_status = MATCHING;
			i++;
		}
		current_ls_node = current_ls_node->next;
	}
	return (matching_status);
}

void	clean_up_dir_content(t_quotes_part **content_list)
{
	t_quotes_part	*current_node;
	t_quotes_part	*tmp_node;

	current_node = *content_list;
	while (current_node != NULL)
	{
		tmp_node = current_node;
		current_node = current_node->next;
		free(tmp_node->part);
		free(tmp_node);
	}
}

void	clean_up_pattern(t_asterix_pattern *pattern)
{
	if (pattern->match_pre_asterix != NULL)
		free(pattern->match_pre_asterix);
	if (pattern->match_post_asterix != NULL)
		free(pattern->match_post_asterix);
}

void	clean_up_wildcard(t_asterix_pattern *pattern, t_quotes_part		**content_list)
{
	clean_up_dir_content(content_list);
	clean_up_pattern(pattern);
}

t_wildcard_code	expand_wildcard(char	*wildcard_str, t_buffer *buffer, t_bool str_is_from_a_lex)
{
	t_asterix_pattern	pattern;
	t_quotes_part		*content_list;

	content_list = NULL;
	determine_current_pattern(wildcard_str, &pattern, buffer);
	if (pattern.type != ONLY_CURRENT_DIRECTORY_PATTERN)
		return (NOT_MATCHING);
	read_current_directory_into_list(&content_list, buffer);
	if (store_matching_list_in_str(&pattern, &content_list, buffer, str_is_from_a_lex) == MATCHING)
		return (clean_up_wildcard(&pattern, &content_list), MATCHING);
	else
		return (clean_up_wildcard(&pattern, &content_list), NOT_MATCHING);
}
// printf("\nnew expanded: %s\n\n", latest_part->part);
// if (pattern.match_pre_asterix != NULL)
// 	printf("%s\n", pattern.match_pre_asterix);
// if (pattern.match_pre_asterix != NULL)
// 	printf("%s\n", pattern.match_post_asterix);

t_wildcard_code	scan_and_try_wildcard(char *total_expanded_str, t_buffer *buffer, t_bool str_is_from_a_lex)
{
	int	i;
	int	asterix_or_dir_found;

	if (total_expanded_str == NULL)
		return (NOT_MATCHING);
	i = 0;
	asterix_or_dir_found = 0;
	while (total_expanded_str[i] != '\0')
	{
		if (total_expanded_str[i] == '*')
			asterix_or_dir_found = 1;
		i++;
	}
	if (asterix_or_dir_found)
		return (expand_wildcard(total_expanded_str, buffer, str_is_from_a_lex));
	else
		return (NOT_MATCHING);
}