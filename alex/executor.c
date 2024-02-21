/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   executor.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/16 16:21:13 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/21 20:21:07 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	replace_std_fd(int fd, int std_fd, t_buffer *buffer)
{
	int	flag;

	flag = dup2(fd, std_fd);
	close(fd);
	if (flag == -1)
		clean_and_exit(FUNC_ERROR, buffer);
}

int	open_infile(t_lexer *lexer, t_buffer *buffer)
{
	int	fd;

	fd = open(lexer->word, O_RDONLY);
	if (fd == -1)
	{
		print_error(NOT_EXIT, lexer->word);
		return (-1);
	}
	replace_std_fd(fd, STDIN_FILENO, buffer);
	return (0);
}

int	check_infile(t_lexer *lexer)
{
	if (access(lexer->word, R_OK) == 0)
		return (0);
	print_error(NOT_EXIT, lexer->word);
	return (-1);
}

int	set_input(t_command *cmd, t_buffer *buffer, int fd_in)
{
	int		flag;
	t_lexer	*lexer_in;

	lexer_in = cmd->in_lst;
	if (lexer_in == NULL && fd_in > 0)
		replace_std_fd(fd_in, STDIN_FILENO, buffer);
	else if (fd_in > 0)
		close(fd_in);
	flag = 0;
	while (lexer_in != NULL && flag == 0)
	{
		if (lexer_in->next == NULL)
			flag = open_infile(lexer_in, buffer);
		else if (lexer_in->token_type != HEREDOC)
			flag = check_infile(lexer_in);
		lexer_in = lexer_in->next;
	}
	return (flag);
}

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

void	open_heredoc(t_lexer *lexer_hd, t_buffer *buffer, int i)
{
	char	*input;
	int		fd;
	char	*filename;

	fd = -1;
	if (lexer_hd->next == NULL)
		filename = open_tempfile(&fd, i, buffer);
	input = readline("> ");
	while (input != NULL && ft_strcmp(input, lexer_hd->word) != 0)
	{
		if (fd != -1)
			ft_putendl_fd(input, fd);
		free(input);
		input = readline("> ");
	}
	if (fd != -1)
	{
		close(fd);
		free(lexer_hd->word);
		lexer_hd->word = filename;
		lexer_hd->token_type = HEREDOC_RESOLVED;
	}
	if (input == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	free(input);
}

void	resolve_heredocs(t_buffer *buffer)
{
	t_command	*cmd;
	t_lexer		*lexer_in;
	int			i;

	cmd = buffer->cmd_list;
	i = 1;
	while (cmd != NULL)
	{
		lexer_in = cmd->in_lst;
		while (lexer_in->next != NULL)
		{
			if (lexer_in->token_type == HEREDOC)
				open_heredoc(lexer_in, buffer, i++);
			lexer_in = lexer_in->next;
		}
		cmd = cmd->next;
	}
}

int	open_outfile(t_lexer *lexer, t_buffer *buffer)
{
	int	fd;

	if (lexer->token_type == OUT)
		fd = open(lexer->word, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else
		fd = open(lexer->word, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		print_error(NOT_EXIT, lexer->word);
		return (-1);
	}
	if (lexer->next == NULL)
		replace_std_fd(fd, STDOUT_FILENO, buffer);
	close(fd);
	return (0);
}

int	set_output(t_command *cmd, t_buffer *buffer, int fd_out)
{
	int		flag;
	t_lexer	*lexer_out;

	lexer_out = cmd->out_lst;
	if (lexer_out == NULL && fd_out > 1)
		replace_std_fd(fd_out, STDOUT_FILENO, buffer);
	else if (fd_out > 1)
		close(fd_out);
	else if (lexer_out == NULL && fd_out == 1)
		if (dup2(buffer->std_out, STDOUT_FILENO) == -1)
			clean_and_exit(FUNC_ERROR, buffer);
	flag = 0;
	while (lexer_out != NULL && flag == 0)
	{
		flag = open_outfile(lexer_out, buffer);
		lexer_out = lexer_out->next;
	}
	return (flag);
}

void	executor(t_buffer *buffer)
{
	t_command	*cmd;
	int			fd_in; // Maybe I don't need it
	int			pipefd[2];
	int			flag;

	resolve_heredocs(buffer);
	cmd = buffer->cmd_list;
	fd_in = 0;
	pipefd[0] = 0;
	while (cmd != NULL)
	{
		flag = 0;
		flag = set_input(cmd, buffer, fd_in);
		if (cmd->next != NULL)
			pipe(pipefd);
		else
			pipefd[1] = 1;
		if (flag == 0)
			flag = set_output(cmd, buffer, pipefd[1]);
		// if (flag == 0)
		// 	exec_command(cmd, buffer);
		cmd = cmd->next;
		fd_in = pipefd[0];
	}
	if (dup2(buffer->std_in, STDIN_FILENO) == -1 || \
			dup2(buffer->std_out, STDOUT_FILENO) == -1)
		clean_and_exit(FUNC_ERROR, buffer);
}
