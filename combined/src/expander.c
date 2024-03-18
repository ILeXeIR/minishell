/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 13:26:29 by rverhoev          #+#    #+#             */
/*   Updated: 2024/03/18 17:13:33 by rverhoev         ###   ########.fr       */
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

void	read_ls_out(t_fds *fd, t_quotes_part	**ls_lst, pid_t	p)
{
	close(fd->fd_out);
	printf("___________\n");

	while (1)
	{
		char *tmp_str = get_next_line(fd->fd_in, 0);
		int j = 0;
		if (tmp_str != NULL)
		{
			while (tmp_str[j] != '\n')
			{
				j++;
			}
			tmp_str[j] = '\0';
		}
		if (tmp_str == NULL)
			break;
		strpart_lstadd_back(ls_lst, strpart_lstnew(tmp_str, 0));
	}
	close(fd->fd_in);
	int status;
	waitpid(p, &status, 0);
	t_quotes_part	*node;

	node = *ls_lst;
	while (node != NULL)
	{
		printf("%s\n", node->part);
		node = node->next;
	}
	printf("___________\n");
}

typedef	struct s_asterix_pattern
{
	char	*match_pre_asterix;
	char	*match_post_asterix;
	int		type;
} t_asterix_pattern;


void	determine_current_pattern(int 	*i, char *wildcard_str, t_asterix_pattern *pattern)
{
	int		start;
	int		len;

	start = *i;
	pattern->type = FILE_TYPE;
	while (wildcard_str[*i] != '*' && wildcard_str[*i] != '\0')
		(*i)++;
	len = *i - start;
	pattern->match_pre_asterix = ft_substr(wildcard_str, start, len);
	while (wildcard_str[*i] == '*')
		(*i)++;
	start = *i;
	while (wildcard_str[*i] != '\0' && wildcard_str[*i] != '\'')
		(*i)++;
	len = *i - start;
	if (wildcard_str[*i] == '\'')
	{
		pattern->type = DIRECTORY_TYPE;
		(*i)++;
	}
	pattern->match_post_asterix = ft_substr(wildcard_str, start, len);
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

int	check_for_matching(t_quotes_part	*ls_current, t_asterix_pattern	*pattern)
{
	int	i;

	i = 0;
	// printf("\npre: %s\t", pattern->match_pre_asterix);
	// printf("part %s \t", ls_current->part);
	if (scan_pre_asterix(0, ls_current, pattern) != MATCHING)
		return (NOT_MATCHING);
	while (ls_current->part[i] != '\0')
	{
		// printf("post: %s\t", pattern->match_post_asterix);
		if (scan_post_asterix(i, ls_current, pattern) == MATCHING)
			return (MATCHING);
		i++;
	}
	return (NOT_MATCHING);
}

int	store_matching_list(t_quotes_part	**ls_lst, t_asterix_pattern	*pattern, t_buffer *buffer, char *wildcard_index_str, char *base_path)
{
	t_quotes_part	*ls_current;

	ls_current = *ls_lst;
	while (ls_current != NULL)
	{
		if (check_for_matching(ls_current, pattern) == MATCHING)
		{
			printf("%s\t", ls_current->part);
			if (ls_current->type == DIRECTORY_TYPE)
			{
				printf("directory recursive:");
				char *new_ls_path;

				new_ls_path = ft_strjoin_v2(base_path, ls_current->part);
				expand_wildcard(wildcard_index_str, buffer, new_ls_path);
			}
		}
		ls_current = ls_current->next;
	}
	return (0);
}

void	expand_wildcard(char	*wildcard_str, t_buffer *buffer, char *base_path)
{
	int				fd_arr_pipe[2];
	t_fds			fd;
	t_quotes_part	*ls_lst;

	ls_lst = NULL;
	pipe(fd_arr_pipe);
	fd.fd_in = fd_arr_pipe[0];
	fd.fd_out = fd_arr_pipe[1];
	pid_t	p;
	int		i;

	i = 0;
	p = fork();
	if (p == 0)
		exec_ls(base_path, &fd);
	else
		read_ls_out(&fd, &ls_lst, p);
	t_asterix_pattern	pattern;
	determine_current_pattern(&i, wildcard_str, &pattern);
	store_matching_list(&ls_lst, &pattern, buffer, &wildcard_str[i], base_path);
	// printf("hello\n");
	// if (pattern.match_pre_asterix != NULL)
	// 	printf("%s\n", pattern.match_pre_asterix);
	// if (pattern.match_pre_asterix != NULL)
	// 	printf("%s\n", pattern.match_post_asterix);
}

void	scan_and_try_wildcard(t_quotes_part	*latest_part, t_buffer *buffer)
{
	int	i;
	int	asterix_or_dir_found;

	i = 0;
	asterix_or_dir_found = 0;
	while (latest_part->part[i] != '\0')
	{
		if (latest_part->part[i] == '*' || latest_part->part[i] == '/')
			asterix_or_dir_found = 1;
		i++;
	}
	if (asterix_or_dir_found)
		expand_wildcard(ft_strdup(latest_part->part), buffer, NULL);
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
	// scan_and_try_wildcard(latest_part, buffer);
	while (latest_part->part[i] != '\0')
	{
		if (latest_part->part[i] == '~' && i == 0)
		{
			// printf("hello\n");
			expand_home(&i, latest_part, buffer);
		}
		else if (latest_part->part[i] == '$' && check_char_after_dollar(latest_part->part[i + 1]) == 0)
		{
			// printf("hello\n");
			build_expanded_part(&i, latest_part, buffer);
 		}
		else
			i++;
		// latest_part = strpart_lstlast(*str_part_lst);
	}
}