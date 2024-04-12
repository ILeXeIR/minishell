/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   executor.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: rverhoev <rverhoev@student.42.fr>            +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/16 16:21:13 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/04/12 18:25:25 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	replace_std_fd(int fd, int std_fd, t_buffer *buffer)
{
	int	flag;

	flag = dup2(fd, std_fd);
	if (fd != buffer->pipefd_in)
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

int	set_input(t_lexer *lexer_in, t_buffer *buffer)
{
	int	flag;

	if (lexer_in == NULL && buffer->pipefd_in > 0)
		replace_std_fd(buffer->pipefd_in, STDIN_FILENO, buffer);
	if (buffer->pipefd_in > 0)
		close(buffer->pipefd_in);
	buffer->pipefd_in = 0;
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

t_bool	get_last_child_status(pid_t pid, t_buffer *buffer)
{
	int	status;

	while (waitpid(pid, &status, 0) == -1 && errno == EINTR)
		continue ;
	if (WIFEXITED(status))
		buffer->exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		buffer->exit_status = 128 + WTERMSIG(status);
		if (buffer->exit_status == 131)
			ft_putstr_fd("Quit (core dumped)\n", 2);
		else if (buffer->exit_status == 130)
			return (TRUE);
	}
	return (FALSE);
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

	if (buffer->exit_status != 0)
	{
		if (fd_out != 1)
			replace_std_fd(fd_out, STDOUT_FILENO, buffer);
		return (buffer->exit_status);
	}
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
	char		*command;
	char		**paths;
	int			i;
	struct stat	file_info;

	if (ft_strchr(cmd, '/') != NULL || *cmd == '\0'
		|| ft_strcmp(cmd, ".") == 0 || ft_strcmp(cmd, "..") == 0)
		return (ft_strdup(cmd));
	paths = ft_split(get_env_value(buffer->env_list, "PATH", ""), ':');
	if (paths == NULL)
		return (NULL);
	i = 0;
	while (paths[i] != NULL)
	{
		command = create_path(paths[i++], cmd);
		if (command == NULL || (stat(command, &file_info) == 0
				&& S_ISREG(file_info.st_mode) && access(command, X_OK) == 0))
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

pid_t	exec_fork(t_buffer *buffer, char *command, char **cmd_args)
{
	pid_t	pid;

	pid = fork();
	if (pid <= 0 && buffer->pipefd_in > 0)
	{
		close(buffer->pipefd_in);
		buffer->pipefd_in = 0;
	}
	if (pid == 0)
	{
		buffer->is_child = TRUE;
		execve(command, cmd_args, buffer->envp);
	}
	return (pid);
}

void	check_command(t_buffer *buffer, char *command, char **cmd_args)
{
	struct stat	file_info;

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

pid_t	exec_command(t_lexer *lexer_arg, t_command *cmd, t_buffer *buffer)
{
	char	*command;
	char	**cmd_args;
	pid_t	pid;

	if (cmd->builtin != NULL)
	{
		cmd->builtin(buffer, lexer_arg->next);
		return (-1);
	}
	command = get_command(lexer_arg->word, buffer);
	if (command == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	cmd_args = get_args_array(lexer_arg);
	if (cmd_args == NULL)
	{
		free(command);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
	check_command(buffer, command, cmd_args);
	if (buffer->exit_status == 0)
		pid = exec_fork(buffer, command, cmd_args);
	else
		pid = 0;
	free(command);
	free(cmd_args);
	if (pid <= 0 && buffer->exit_status == 0)
		clean_and_exit(FUNC_ERROR, buffer);
	return (pid);
}

t_bool	is_cmd_in_pipe(t_command *cmd)
{
	if (cmd->operator == PIPE)
		return (TRUE);
	if (cmd->next != NULL && cmd->next->operator == PIPE)
		return (TRUE);
	return (FALSE);
}

t_command	*handle_logical_operators(t_command *cmd, int exit_status)
{
	int	skip_cmd;

	if (cmd == NULL)
		return (NULL);
	skip_cmd = 0;
	while (cmd != NULL && \
			((cmd->operator == AND_OPERATOR && exit_status > 0) || \
			(cmd->operator == OR_OPERATOR && exit_status == 0)))
	{
		skip_cmd = cmd->cmd_group_len + 1;
		while (skip_cmd > 0)
		{
			if (!(skip_cmd == 1 && cmd->next != NULL && \
					cmd->next->operator == PIPE))
				skip_cmd--;
			cmd = cmd->next;
		}
	}
	return (cmd);
}

t_bool	wait_all_children(pid_t pid, t_buffer *buffer)
{
	t_bool	is_interrupted;
	int		status;

	is_interrupted = FALSE;
	if (pid > 0)
		is_interrupted = get_last_child_status(pid, buffer);
	if (dup2(buffer->std_in, STDIN_FILENO) == -1 || \
			dup2(buffer->std_out, STDOUT_FILENO) == -1)
		clean_and_exit(FUNC_ERROR, buffer);
	while (wait(&status) != -1 || errno == EINTR)
		if (WIFSIGNALED(status) && WTERMSIG(status) == 2)
			is_interrupted = TRUE;
	return (is_interrupted);
}

void	executor(t_buffer *buffer)
{
	t_command	*cmd;
	int			pipefd[2];
	pid_t		pid;
	t_bool		is_interrupted;

	resolve_heredocs(buffer);
	if (buffer->exit_status == 130)
		return ;
	define_signals(buffer, EXECUTION);
	cmd = buffer->cmd_list;
	is_interrupted = FALSE;
	while (cmd != NULL && is_interrupted == FALSE)
	{
		pid = 0;
		buffer->is_pipe = is_cmd_in_pipe(cmd);
		buffer->exit_status = 0;
		buffer->exit_status = set_input(cmd->in_lst, buffer);
		if (cmd->next != NULL && cmd->next->operator == PIPE)
		{
			pipe(pipefd);
			buffer->pipefd_in = pipefd[0];
		}
		else
			pipefd[1] = 1;
		buffer->exit_status = set_output(cmd->out_lst, buffer, pipefd[1]);
		if (buffer->exit_status == 0 && cmd->arg_lst != NULL)
			pid = exec_command(cmd->arg_lst, cmd, buffer);
		if (cmd->next == NULL || cmd->next->operator != PIPE)
			is_interrupted = wait_all_children(pid, buffer);
		cmd = handle_logical_operators(cmd->next, buffer->exit_status);
	}
}
