/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/01 09:19:56 by rverhoev          #+#    #+#             */
/*   Updated: 2024/03/01 10:25:32 by rverhoev         ###   ########.fr       */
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
	printf("%s, %s\n", check_buf, eof);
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
	printf("buf = %s\n", *buf);
	if (!*buf)
		return (ctrl_d_case_warning(buf, eof), SUCCESS);
	else if (*buf == (void *)CTRL_C_RETURN)
		return (ctrl_c_case_cleanup(input), CTRL_C_RETURN);
	combine_buffer_strs(input, buf, eof, buffer);
	add_history(*buf);
	return (SUCCESS);
}

static void	init_buffer(char **input)
{
	*input = malloc(sizeof(char));
	*input[0] = '\0';
}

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
		lexer_hd->token_type = HEREDOC_UNRESOLVED;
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
	if (buf == (void *)CTRL_C_RETURN && fd != -1)
		close(fd);
	if (buf != NULL && buf != (void *)CTRL_C_RETURN && buf != (void *)CTRL_D_RETURN)
		free(buf);
	write_file_and_cleanup(&input, filename, &fd, lexer_hd);
}
// printf("file = %s\n", filename);