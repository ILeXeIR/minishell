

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

void	expand_wildcard(char	*wildcard_str, t_buffer *buffer, char *base_path);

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
		if (latest_part->part[i] == '*')
			asterix_or_dir_found = 1;
		i++;
	}
	if (asterix_or_dir_found)
		expand_wildcard(ft_strdup(latest_part->part), buffer, NULL);
}
