/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/01 09:19:56 by rverhoev          #+#    #+#             */
/*   Updated: 2024/03/04 07:47:22 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>
#include "heredoc.h"
#include <sys/types.h>
#include <sys/wait.h>
#include "../minishell.h"
#include "heredoc.h"

char	*open_tempfile(int *fd, int i, t_buffer *buffer)
{
	char	*num;
	char	*filename;

	num = ft_itoa(i);
	if (num == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	filename = ft_strjoin(".heredoc_", num);
	free(num);
	if (filename == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	*fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (*fd != -1)
		return (filename);
	free(filename);
	clean_and_exit(TEMPFILE_ERROR, buffer);
	return (NULL);
}

static int	heredoc_compare(char *buf, char *eof, t_buffer *buffer)
{
	int 	len1;
	char	*check_buf;
	int		result;

	if (buf == NULL)
		return (1);
	len1 = ft_strlen(buf);
	if (buf[len1 - 1] == '\n' && eof[ft_strlen(eof)] != '\n')
		len1--;
 	check_buf = malloc(sizeof(char) * (len1 + 1));
	if (!check_buf)
		clean_and_exit(MALLOC_ERROR, buffer);
	ft_strlcpy(check_buf, buf, len1 + 1);
	// printf("%s, %s\n", check_buf, eof);
	result = ft_strcmp(check_buf, eof);
	free(check_buf);
	return (result);
}

static void	ctrl_c_case_cleanup(char **input)
{
	if (*input != NULL)
		free(*input);
	*input = (void *)CTRL_C_RETURN;
}

static void	ctrl_d_case_warning(char **buf, char *eof)
{
	printf("minishell: warning: here-document delimited by end-of-file (wanted `%s')\n", eof);// specify the line as in bash?
	*buf = (void *)CTRL_D_RETURN;
}

static	void	combine_buffer_strs(char **input, char **buf, char *eof, t_buffer *buffer)
{
	char	*tmp_buf;

	tmp_buf = malloc(sizeof(char) * (ft_strlen(*input) + 1));
	if (!tmp_buf)
	{
		free(*buf);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
	ft_strcpy(tmp_buf, *input);
	*input = ft_realloc(*input, (ft_strlen(*input) + ft_strlen(*buf) + 1));
	if (!input)
	{
		free(*buf);
		free(tmp_buf);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
	ft_strcpy(*input, tmp_buf);
	if (heredoc_compare(*buf, eof, buffer) != 0)
		ft_strcat(*input, *buf);
	free(tmp_buf);
}

static	int	heredoc_loop(char **input, char **buf, char *eof, t_buffer *buffer)
{
	if (*buf != NULL)
		free(*buf);
	*buf = gnl_minishell(0);
	// printf("buf = %s\n", *buf);
	if (!*buf)
		return (ctrl_d_case_warning(buf, eof), SUCCESS);
	else if (*buf == (void *)CTRL_C_RETURN)
		return (ctrl_c_case_cleanup(input), CTRL_C_RETURN);
	combine_buffer_strs(input, buf, eof, buffer);
	add_history(*buf);
	return (SUCCESS);
}

// static void	init_buffer(char **input)
// {
// 	*input = malloc(sizeof(char));
// 	*input[0] = '\0';
// }

static void	write_file_and_cleanup(char **input, char	*filename, int *fd, t_lexer *lexer_hd)
{
	if (*fd != -1 && *input != (void *)CTRL_C_RETURN)
	{
		add_history(*input);
		write(*fd, *input, ft_strlen(*input));
		close(*fd);
		free(lexer_hd->word);
		free(*input);
		lexer_hd->word = filename;
		lexer_hd->token_type = HEREDOC_RESOLVED;
	}
	else if (*input == (void *)CTRL_C_RETURN)
	{
		// free(lexer_hd->word);
		// lexer_hd->token_type = HEREDOC_UNRESOLVED;
	}
}

void	open_heredoc(t_lexer *lexer_hd, t_buffer *buffer, int i)
{
	char	*input;
	int		fd;
	char	*filename;
	char	*buf;

	fd = -1;
	if (lexer_hd->next == NULL)
		filename = open_tempfile(&fd, i, buffer);
	input = gnl_minishell(0);
	if (!input)
		clean_and_exit(MALLOC_ERROR, buffer);
	buf = NULL;
	while (input != (void *)CTRL_C_RETURN
		&& buf != (void *)CTRL_D_RETURN
		&& heredoc_compare(buf, lexer_hd->word, buffer) != 0
		&& heredoc_compare(input, lexer_hd->word, buffer) != 0)
	{
		heredoc_loop(&input, &buf, lexer_hd->word, buffer);
	}
	// printf("fd heredoc %d\n");
	if (buf != NULL && buf != (void *)CTRL_C_RETURN && buf != (void *)CTRL_D_RETURN)
		free(buf);
	write_file_and_cleanup(&input, filename, &fd, lexer_hd);
	if (fd != -1)//buf == (void *)CTRL_C_RETURN && 
		close(fd);
}
// printf("file = %s\n", filename);