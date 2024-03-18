/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/16 16:21:13 by alpetukh          #+#    #+#             */
/*   Updated: 2024/03/17 16:51:38 by rikverhoeve      ###   ########.fr       */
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
		return (1);
	}
	replace_std_fd(fd, STDIN_FILENO, buffer);
	return (0);
}

int	check_infile(t_lexer *lexer)
{
	if (access(lexer->word, R_OK) == 0)
		return (0);
	print_error(NOT_EXIT, lexer->word);
	return (1);
}

int	set_input(t_lexer *lexer_in, t_buffer *buffer, int fd_in)
{
	int		flag;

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

// char	*open_tempfile(int *fd, int i, t_buffer *buffer)
// {
// 	char	*num;
// 	char	*filename;

// 	num = ft_itoa(i);
// 	if (num == NULL)
// 		clean_and_exit(MALLOC_ERROR, buffer);
// 	filename = ft_strjoin(".heredoc_", num);
// 	free(num);
// 	if (filename == NULL)
// 		clean_and_exit(MALLOC_ERROR, buffer);
// 	*fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
// 	if (*fd != -1)
// 		return (filename);
// 	free(filename);
// 	clean_and_exit(TEMPFILE_ERROR, buffer);
// 	return (NULL);
// }

// void	open_heredoc(t_lexer *lexer_hd, t_buffer *buffer, int i)
// {
// 	char	*input;
// 	int		fd;
// 	char	*filename;

// 	fd = -1;
// 	if (lexer_hd->next == NULL)
// 		filename = open_tempfile(&fd, i, buffer);
// 	input = readline("> ");
// 	while (input != NULL && ft_strcmp(input, lexer_hd->word) != 0)
// 	{
// 		if (fd != -1)
// 			ft_putendl_fd(input, fd);
// 		free(input);
// 		input = readline("> ");
// 	}
// 	if (fd != -1)
// 	{
// 		close(fd);
// 		free(lexer_hd->word);
// 		lexer_hd->word = filename;
// 		lexer_hd->token_type = HEREDOC_RESOLVED;
// 	}
// 	if (input == NULL)
// 		clean_and_exit(MALLOC_ERROR, buffer);
// 	free(input);
// }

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
		while (lexer_in != NULL)
		{
			// if (lexer_in->token_type == HEREDOC)
			// 	open_heredoc(lexer_in, buffer, i++);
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
		return (1);
	}
	if (lexer->next == NULL)
		replace_std_fd(fd, STDOUT_FILENO, buffer);
	close(fd);
	return (0);
}

int	set_output(t_lexer *lexer_out, t_buffer *buffer, int fd_out)
{
	int		flag;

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

char	*create_path(char *s1, char *s2)
{
	char	*new_str;
	size_t	len1;
	size_t	len2;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	new_str = (char *)malloc(len1 + len2 + 2);
	if (new_str == NULL)
		return (NULL);
	ft_strlcpy(new_str, s1, len1 + 1);
	new_str[len1] = '/';
	ft_strlcpy(new_str + len1 + 1, s2, len2 + 1);
	return (new_str);
}

char	*get_command(char *cmd, t_buffer *buffer)
{
	char	*command;
	char	**paths;
	int		i;

	if (ft_strchr(cmd, '/') != NULL)
		return (ft_strdup(cmd));
	paths = ft_split(get_env_value(buffer, "PATH"), ':');
	if (paths == NULL)
		return (NULL);
	i = 0;
	while (paths[i] != NULL)
	{
		command = create_path(paths[i++], cmd);
		if (command == NULL || access(command, X_OK) == 0)
		{
			free_array(paths);
			return (command);
		}
		free(command);
	}
	free_array(paths);
	return (ft_strdup(cmd));
}

int	get_lexer_list_len(t_lexer *lexer)
{
	int	i;

	i = 0;
	while (lexer != NULL)
	{
		i++;
		lexer = lexer->next;
	}
	return (i);
}

char	**get_args_array(t_lexer *lexer)
{
	char	**cmd_args;
	int		len;
	int		i;

	len = get_lexer_list_len(lexer);
	cmd_args = (char **)malloc((len + 1) * sizeof(char *));
	if (cmd_args == NULL)
		return (NULL);
	cmd_args[len] = NULL;
	i = 0;
	while (lexer != NULL)
	{
		cmd_args[i++] = lexer->word;
		lexer = lexer->next;
	}
	return (cmd_args);
}

void	builtin_case(t_command	*cmd, t_lexer *arg_lst, t_buffer *buffer)
{
	// dprintf(2, "hello builtin chosen\n");
	// g_signal = 0;
	cmd->builtin(buffer, cmd, arg_lst->next);
}

pid_t	exec_command(t_lexer *lexer, t_command	*cmd, t_buffer *buffer, int pipefd_in)
{
	char	*command;
	char	**cmd_args;
	pid_t	pid;

	// dprintf(2, "exec current cmd %s\n", cmd->arg_lst->word);
	if (buffer->cmd_list->builtin != NULL)
	{
		// dprintf(2, "builtin: %p, %p\n", (char *)buffer->cmd_list->builtin, buffer->cmd_list->builtin);
		builtin_case(cmd, lexer, buffer);
		return (-1);
	}
	cmd_args = NULL;
	command = get_command(lexer->word, buffer);
	if (command != NULL)
		cmd_args = get_args_array(lexer);
	if (command == NULL || cmd_args == NULL)
	{
		if (command != NULL)
			free(command);
		if (pipefd_in > 0)
			close(pipefd_in);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
	if (access(command, F_OK) != 0)
		buffer->exit_status = 127;
	else if (access(command, X_OK) != 0)
		buffer->exit_status = 126;
	// dprintf(2, "exec current access from %s: %d\n", command, buffer->exit_status);
	pid = fork();
	if (pid <= 0 && pipefd_in > 0)
	{
		close(pipefd_in);
	}
	if (pid == 0)
	{
		execve(command, cmd_args, NULL);
		buffer->err_msg = *cmd_args;
	}
	free(command);
	free(cmd_args);
	if (pid <= 0)
		clean_and_exit(FUNC_ERROR, buffer);
	return (pid);
}

void	executor(t_buffer *buffer)
{
	t_command	*cmd;
	int			pipefd[2];
	int			status;
	pid_t		pid;

	// resolve_heredocs(buffer);
	cmd = buffer->cmd_list;
	if (cmd != NULL && cmd->next != 0)
		buffer->is_pipe = TRUE;
	else
		buffer->is_pipe = FALSE;
	pipefd[0] = 0;
	pid = 0;
	while (cmd != NULL)
	{
		buffer->exit_status = 0;
		buffer->exit_status = set_input(cmd->in_lst, buffer, pipefd[0]);
		if (cmd->next != NULL)
			pipe(pipefd);
		else
			pipefd[1] = 1;
		// if (buffer->exit_status != 0)
		// 	close(pipefd[1]);
		// if (buffer->exit_status == 0)
        // 	buffer->exit_status = set_output(cmd->out_lst, buffer, pipefd[1]);
		
		// dprintf(2, "after input set %d\n", buffer->exit_status);
		if (buffer->exit_status == 0)
			buffer->exit_status = set_output(cmd->out_lst, buffer, pipefd[1]);
		else
    		replace_std_fd(pipefd[1], STDOUT_FILENO, buffer);
		if (buffer->exit_status == 0 && cmd->arg_lst != NULL)
			pid = exec_command(cmd->arg_lst, cmd, buffer, pipefd[0]);
		cmd = cmd->next;
	}
	if (pid > 0)
	{
		waitpid(pid, &status, 0);
		if (WIFEXITED(status))
			buffer->exit_status = WEXITSTATUS(status);
		// dprintf(2, "child exit status %d\n", buffer->exit_status);
	}
	while (wait(NULL) != -1)
		continue ;
	if (dup2(buffer->std_in, STDIN_FILENO) == -1 || \
			dup2(buffer->std_out, STDOUT_FILENO) == -1)
		clean_and_exit(FUNC_ERROR, buffer);
}
