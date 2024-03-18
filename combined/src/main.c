/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/01 19:15:59 by alpetukh          #+#    #+#             */
/*   Updated: 2024/03/18 13:51:36 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal;

void	print_error(int code, char *err_msg)
{
	ft_putstr_fd("minishell: ", 2);
	if (code == ERROR)
		ft_putstr_fd("too many arguments", 2);
	else if (err_msg != NULL)
		ft_putstr_fd(err_msg, 2);
	if (err_msg != NULL && errno != 0)
		ft_putstr_fd(": ", 2);
	if (errno != 0)
		ft_putstr_fd(strerror(errno), 2);
	ft_putstr_fd("\n", 2);
}

void	free_cmd_list(t_buffer *buffer)
{
	t_command	*cmd;

	while (buffer->cmd_list != NULL)
	{
		cmd = buffer->cmd_list;
		buffer->cmd_list = cmd->next;
		free(cmd);
	}
}

void	clean_and_exit(t_exit_code code, t_buffer *buffer)
{
	if (code > 0)
		print_error(code, buffer->err_msg);
	// if (code != NOT_EXIT)
	// 	free_env_list(buffer);
	// free_cmd_list(buffer);
	// free_lex_ptrs(buffer);
	buffer->lexer_list = NULL;
	if (buffer->std_in != -1 && code != NOT_EXIT)
		close(buffer->std_in);
	if (buffer->std_out != -1 && code != NOT_EXIT)
		close(buffer->std_out);
	buffer->err_msg = NULL; // No need to free it?
	if (code >= 0)
		exit(code);
}

void	init_buffer(t_buffer *buffer)
{
	buffer->env_list = NULL;
	buffer->lexer_list = NULL;
	buffer->cmd_list = NULL;
	buffer->err_msg = NULL;
	buffer->std_in = dup(STDIN_FILENO);
	buffer->std_out = dup(STDOUT_FILENO);
	buffer->exit_status = 0;
	if (buffer->std_in == -1 || buffer->std_out == -1)
		clean_and_exit(FUNC_ERROR, buffer);
}

void	free_array(char **array)
{
	int	i;

	if (array == NULL)
		return ;
	i = 0;
	while (array[i] != NULL)
		free(array[i++]);
	free(array);
}

void ctrl_backslash_handler(int signum)
{
	rl_on_new_line();
	rl_redisplay();
}

void ctrl_c_handler(int signum)
{
	g_signal = 130;
	ft_putstr_fd("\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	init_signals()
{
	struct sigaction	ctrl_c;
	struct sigaction	ctrl_back_slash;

	g_signal = 0;
	ft_memset(&ctrl_c, 0, sizeof(ctrl_c));
	ctrl_c.sa_handler = ctrl_c_handler;
	if (sigaction(SIGINT, &ctrl_c, NULL) == -1)
	{
		perror("sigaction");
		exit(0);
	}
	ft_memset(&ctrl_back_slash, 0, sizeof(ctrl_back_slash));
	ctrl_back_slash.sa_handler = ctrl_backslash_handler;
	if (sigaction(SIGQUIT, &ctrl_back_slash, NULL) == -1)
	{
		perror("sigaction");
		exit(0);
	}
}

int	loop(t_buffer	*buffer)
{
	char	*line;

	while (1)
	{
		g_signal = 0;
		line = readline("Minishell>");
		if (!line)
			return (free(line), free_env_list(buffer), 1);
		else if (*line == '\0')
		{
			free(line);
			continue;
		}
		add_history(line);
		buffer->exit_status = 0;
		lexer(line, buffer);
		// print_lex(buffer->lexer_list);
		parser(&buffer->cmd_list, &buffer->lexer_list, buffer);
		// print_cmd_lst(buffer->cmd_list);
		if (buffer->exit_status == SYNTAX_ERROR)
			continue;
		executor(buffer);
		free(line);
		// printf("Exit status: %d, signal: %d\n", buffer->exit_status, g_signal);
		clean_and_exit(NOT_EXIT, buffer);
	}
	return (0);
}

void	backup_env_vars(t_buffer	*buffer)
{
	t_env	*var;

	buffer->backup_env_list = NULL;
	var = get_env(buffer, "HOME");
	add_new_env(buffer, &buffer->backup_env_list, ft_strdup("HOME"), ft_strdup(var->value));
}

int	main(int argc, char *argv[], char *envp[])
{
	char		*input;
	t_buffer	buffer;

	if (argc > 2)
		return (printf("minishell: too many arguments\n"), 0);
	init_buffer(&buffer);
	init_signals();
	if (argc > 1)
		clean_and_exit(ERROR, &buffer);
	(void)argv;
	clone_environment(envp, &buffer);
	backup_env_vars(&buffer);
	loop(&buffer);
	return (0);
}
