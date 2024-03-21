/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   executor.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: rverhoev <rverhoev@student.42.fr>            +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/16 16:21:13 by alpetukh      #+#    #+#                 */
<<<<<<< HEAD
/*   Updated: 2024/03/07 19:40:58 by alpetukh      ########   odam.nl         */
=======
/*   Updated: 2024/03/15 19:13:15 by alpetukh      ########   odam.nl         */
>>>>>>> master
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
	int	flag;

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

void	get_last_child_status(pid_t pid, t_buffer *buffer)
{
	int	status;

	while (waitpid(pid, &status, 0) == -1 && errno == EINTR)
		continue ;
	if (WIFEXITED(status))
		buffer->exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		buffer->exit_status = 128 + WTERMSIG(status);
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

	if (ft_strncmp(cmd, "~/", 2) == 0)
		return (ft_strjoin(get_env_value(buffer, "HOME"), cmd + 1));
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

pid_t	exec_fork(t_buffer *buffer, int fd, char *command, char **cmd_args)
{
	pid_t	pid;

	pid = fork();
	if (pid <= 0 && fd > 0)
		close(fd);
	if (pid == 0)
	{
		buffer->is_child = TRUE;
		execve(command, cmd_args, buffer->envp);
	}
	return (pid);
}

void	check_command(t_buffer *buffer, int fd, char *command, char **cmd_args)
{
	struct stat	file_info;

	if (command == NULL || cmd_args == NULL)
	{
		if (command != NULL)
			free(command);
		if (fd > 0)
			close(fd);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
	if (ft_strchr(command, '/') == NULL)
	{
		buffer->exit_status = 127;
		ft_putstr_fd(*cmd_args, 2);
		ft_putstr_fd(": command not found\n", 2);
		return ;
	}
	if (stat(command, &file_info) < 0)
	{
		if (errno == EACCES)
			buffer->exit_status = 126;
		else
			buffer->exit_status = 127;
	}
	else
	{
		if (S_ISDIR(file_info.st_mode))
		{
			errno = EISDIR;
			buffer->exit_status = 126;
		}
		else if (access(command, X_OK) != 0)
			buffer->exit_status = 126;
	}
	if (buffer->exit_status != 0)
		print_error(NOT_EXIT, command);
}

pid_t	exec_command(t_lexer *lexer, t_buffer *buffer, int pipefd_in)
{
	char	*command;
	char	**cmd_args;
	pid_t	pid;

	cmd_args = NULL;
	command = get_command(lexer->word, buffer);
	if (command != NULL)
		cmd_args = get_args_array(lexer);
<<<<<<< HEAD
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
	pid = fork();
	if (pid <= 0 && pipefd_in > 0)
		close(pipefd_in);
	if (pid == 0)
	{
		execve(command, cmd_args, NULL);
		// printf("FLAG\n");
		buffer->err_msg = *cmd_args;
	}
=======
	check_command(buffer, pipefd_in, command, cmd_args);
	if (buffer->exit_status == 0)
		pid = exec_fork(buffer, pipefd_in, command, cmd_args);
	else
		pid = 0;
>>>>>>> master
	free(command);
	free(cmd_args);
	if (pid <= 0 && buffer->exit_status == 0)
		clean_and_exit(FUNC_ERROR, buffer);
	return (pid);
}

void	executor(t_buffer *buffer)
{
	t_command	*cmd;
	int			pipefd[2];
	pid_t		pid;

	resolve_heredocs(buffer);
	if (buffer->exit_status == 130)
		return ;
	define_signals(buffer, EXECUTION);
	cmd = buffer->cmd_list;
	// if (cmd != NULL && cmd->next != 0)
	// 	buffer->is_pipe = TRUE;
	// else
	// 	buffer->is_pipe = FALSE;
	pipefd[0] = 0;
	while (cmd != NULL)
	{
		pid = 0;
		buffer->exit_status = 0;
		buffer->exit_status = set_input(cmd->in_lst, buffer, pipefd[0]);
		if (cmd->next != NULL)
			pipe(pipefd);
		else
			pipefd[1] = 1;
		if (buffer->exit_status == 0)
			buffer->exit_status = set_output(cmd->out_lst, buffer, pipefd[1]);
		else if (pipefd[1] != 1)
			replace_std_fd(pipefd[1], STDOUT_FILENO, buffer);
		if (buffer->exit_status == 0 && cmd->arg_lst != NULL)
			pid = exec_command(cmd->arg_lst, buffer, pipefd[0]);
		cmd = cmd->next;
	}
	if (pid > 0)
<<<<<<< HEAD
	{
		while (waitpid(pid, &status, 0) == -1 && errno == EINTR)
			continue ;
		printf("pid: %d, status: %d\n", pid, status);
		if (WIFEXITED(status))
		{
			printf("Child process exited with status: %d\n", WEXITSTATUS(status));
			buffer->exit_status = WEXITSTATUS(status);
		}
		else if (WIFSIGNALED(status))
		{
			int signal_number = WTERMSIG(status);
			printf("Child process terminated by signal: %d\n", signal_number);
			if (signal_number == SIGINT)
				printf("Child process was interrupted by SIGINT\n");
			else if (signal_number == SIGQUIT)
				printf("Child process was interrupted by SIGQUIT\n");
		}
	}
	while (wait(NULL) != -1)
		continue ;
=======
		get_last_child_status(pid, buffer);
>>>>>>> master
	if (dup2(buffer->std_in, STDIN_FILENO) == -1 || \
			dup2(buffer->std_out, STDOUT_FILENO) == -1)
		clean_and_exit(FUNC_ERROR, buffer);
	while (wait(NULL) != -1)
		continue ;
	if (buffer->exit_status == 131)
		ft_putstr_fd("Quit (core dumped)\n", 2);
}
