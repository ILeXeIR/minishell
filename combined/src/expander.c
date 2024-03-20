/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 13:26:29 by rverhoev          #+#    #+#             */
/*   Updated: 2024/03/20 20:58:44 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

#define EXTRA_SIZE_FOR_SPACE 1
#define EXTRA_SIZE_FOR_TERMINATOR 1

extern int	g_signal;

int		check_char_after_dollar(char chr);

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


static t_expand_code	build_expanded_part(int *i, t_quotes_part	*latest_part, t_buffer *buffer)
{
	int		start;
	int		len;
	char	*expanded_str;
	char	*compare_key;

	(*i)++;
	start = (*i);
	if (latest_part->part[(*i)] == '?')
	{
		len = 1;
		expand_errno_case(&expanded_str, i, buffer);
		insert_expanded_str(expanded_str, latest_part, len, start, *i);
		return (EXPANDED);
	}
	else
		while (special_char_list(latest_part->part[(*i)]) == 0 && latest_part->part[(*i)] != ' ' && latest_part->part[(*i)] != '\0')
			(*i)++;
	len = (*i) - start;
	compare_key = ft_substr(latest_part->part, start, len);
	expanded_str = get_env_value(buffer, compare_key);
	free(compare_key);
	compare_key = NULL;
	if (expanded_str[0] != '\0')
		insert_expanded_str(expanded_str, latest_part, len, start, *i);
	else
	{
		ft_strcpy(&latest_part->part[start - 1], &latest_part->part[*i]);
		*i = start - 1;
		return (NOT_EXPANDED);
	}
	// if (latest_part->part[(*i)] == '\0')
	// 	return ;
	return (EXPANDED);

	// (*i)++;
	// start = (*i);
	// //loop again in case of ' ' in env var.
	// while (special_char_list(latest_part->part[(*i)]) == 0 && latest_part->part[(*i)] != ' ' && latest_part->part[(*i)] != '\0')
	// 	(*i)++;
	// len = (*i) - start;
	// strpart_lstadd_back(&latest_part, strpart_lstnew(ft_substr(latest_part->part, start, len), NOQUOTES));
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
		|| latest_part->part[*i] == '\0'
		|| latest_part->part[*i] == '$'
		|| latest_part->part[*i] == ';'))
		return ;
	if (latest_part->part[*i] == ';')
		(*i)++;
	len = (*i) - start;
	if (latest_part->part[*i] == '$' && check_char_after_dollar(latest_part->part[*i + 1]) == 0)
	{
		if (build_expanded_part(i, latest_part, buffer) == NOT_EXPANDED)
			return;
	}
	else if (latest_part->part[*i] == '$' && check_char_after_dollar(latest_part->part[*i + 1]) != 0)
		return ;
	if (latest_part->part[*i - 1] == ';' && latest_part->part[*i] != '\0')
		return ;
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

int		check_char_after_dollar(char chr)
{
	if (chr == '}' || chr == '\0' || chr == '{' || chr == '~'
		|| chr == '\'' || chr == '.' || chr == ','
		|| chr == ';' || chr == ':'
		|| chr == '[' || chr == ']'
		|| chr == '+' || chr == '='
		|| chr == '`')
		return (1);
	return (0);
}

typedef struct s_fds
{
	int	fd_in;
	int	fd_out;
} t_fds;

void	exec_ls(char *path, t_fds *fd)
{
	char **args;

	args = malloc(sizeof(char *) * 3);
	args[0] = ft_strdup("/bin/ls");
	args[1] = path;
	args[2] = NULL;
	close(fd->fd_in);
	dup2(fd->fd_out, STDOUT_FILENO);
	execve("/bin/ls", args, NULL);
}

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
		// printf("scan; %s----%s \t", &ls_current->part[start + i], &pattern->match_post_asterix[i]);
		while (ls_current->part[start + i] == pattern->match_post_asterix[i] && ls_current->part[start + i] != '\0')
			i++;
		if (pattern->match_post_asterix[i] == '\0' && ls_current->part[start + i] == '\0')
			return (MATCHING);
		return (NOT_MATCHING);
	}
	return (MATCHING);
}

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
		if (ft_strcmp(dir_data->d_name, "..") != 0 && ft_strcmp(dir_data->d_name, ".") != 0)
			strpart_lstadd_back(content_list, strpart_lstnew(ft_strdup(dir_data->d_name), 0));
		dir_data = readdir(dir_stream);
	}
	sort_linked_list_alphabetical(content_list);
	closedir(dir_stream);
}

t_wildcard_code	check_for_matching(t_quotes_part	*current_ls_node, t_asterix_pattern	*pattern)
{
	int	i;

	i = 0;
	// printf("\npre: %p\t", pattern->match_pre_asterix);
	// printf("part %p \t", ls_current->part);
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

t_wildcard_code	store_matching_list_in_str(t_asterix_pattern	 *pattern
				, t_quotes_part		**content_list, t_buffer *buffer)
{
	t_quotes_part	*current_ls_node;
	char 			*expanded_str;
	char			*temp_str;
	t_wildcard_code	matching_status;

	matching_status = NOT_MATCHING;
	current_ls_node = *content_list;
	expanded_str = NULL;
	while (current_ls_node != NULL)
	{
		if (check_for_matching(current_ls_node, pattern) == MATCHING)
		{
			// if (expanded_str == NULL)
			// 	expanded_str = ft_strdup(current_ls_node->part);
			// else
			// {
			// 	temp_str = ft_strdup(expanded_str);
			// 	free(expanded_str);
			// 	expanded_str = ft_strjoin_v2(temp_str, " ");
			// 	free(temp_str);
			// 	temp_str = ft_strdup(expanded_str);
			// 	free(expanded_str);
			// 	expanded_str = ft_strjoin_v2(temp_str, current_ls_node->part);
			// 	free(temp_str);
			// }
			// printf("%s\n", current_ls_node->part);
			lex_lstadd_back(&buffer->lexer_list, lex_lstnew(ft_strdup(current_ls_node->part), WORD));
			matching_status = MATCHING;
		}
		current_ls_node = current_ls_node->next;
	}
	// if (expanded_str != NULL)
	// {
	// 	free(latest_part->part);
	// 	latest_part->part = expanded_str;
	// }
	return (matching_status);
}

t_wildcard_code	expand_wildcard(char	*wildcard_str, t_buffer *buffer)
{
	t_asterix_pattern	pattern;
	t_quotes_part		*content_list;

	content_list = NULL;
	determine_current_pattern(wildcard_str, &pattern, buffer);
	if (pattern.type != ONLY_CURRENT_DIRECTORY_PATTERN)
		return (NOT_MATCHING);
	read_current_directory_into_list(&content_list, buffer);
	if (store_matching_list_in_str(&pattern, &content_list, buffer) == MATCHING)
		return (MATCHING);
	else
		return (NOT_MATCHING);
	// printf("\nnew expanded: %s\n\n", latest_part->part);
	// if (pattern.match_pre_asterix != NULL)
	// 	printf("%s\n", pattern.match_pre_asterix);
	// if (pattern.match_pre_asterix != NULL)
	// 	printf("%s\n", pattern.match_post_asterix);
}

t_wildcard_code	scan_and_try_wildcard(char *total_expanded_str, t_buffer *buffer)
{
	int	i;
	int	asterix_or_dir_found;

	i = 0;
	asterix_or_dir_found = 0;
	while (total_expanded_str[i] != '\0')
	{
		if (total_expanded_str[i] == '*')
			asterix_or_dir_found = 1;
		i++;
	}
	if (asterix_or_dir_found)
		return (expand_wildcard(total_expanded_str, buffer));
	else
		return (NOT_MATCHING);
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
		if (latest_part->part[i] == '~' && i == 0)
		{
			expand_home(&i, latest_part, buffer);
		}
		else if (latest_part->part[i] == '$' && check_char_after_dollar(latest_part->part[i + 1]) == 0)
		{
			build_expanded_part(&i, latest_part, buffer);
 		}
		else
			i++;
		// latest_part = strpart_lstlast(*str_part_lst);
	}
}