/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/01 19:15:59 by alpetukh          #+#    #+#             */
/*   Updated: 2024/03/21 16:45:23 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal = 0;

void	print_error(t_exit_code code, char *err_msg)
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
	else if (code == EXIT_BUILTIN)
		exit(buffer->exit_status);
}

void	ctrl_c_handler(int signum)
{
	(void)signum;
	g_signal = 130;
	printf("^C");
}

void	ctrl_backslash_handler(int signum)
{
	(void)signum;
	g_signal = 131;
}

void	ctrl_c_handler_inter(int signum)
{
	(void)signum;
	g_signal = 130;
	ft_putstr_fd("\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	define_signals(t_buffer *buffer, t_sig_mode mode)
{
	if (mode == INTERACTIVE)
	{
		buffer->ctrl_c.sa_handler = ctrl_c_handler_inter;
		buffer->ctrl_back_slash.sa_handler = SIG_IGN;
	}
	else if (mode == HEREDOC_PARENT)
		buffer->ctrl_c.sa_handler = ctrl_c_handler;
	else if (mode == HEREDOC_CHILD)
		buffer->ctrl_c.sa_handler = SIG_DFL;
	else if (mode == EXECUTION)
	{
		buffer->ctrl_c.sa_handler = ctrl_c_handler;
		buffer->ctrl_back_slash.sa_handler = ctrl_backslash_handler;
	}
	if (sigaction(SIGINT, &buffer->ctrl_c, NULL) == -1)
		clean_and_exit(FUNC_ERROR, buffer);
	if (sigaction(SIGQUIT, &buffer->ctrl_back_slash, NULL) == -1)
		clean_and_exit(FUNC_ERROR, buffer);
}

void	init_buffer(t_buffer *buffer)
{
	buffer->env_list = NULL;
	buffer->lexer_list = NULL;
	buffer->cmd_list = NULL;
	buffer->lex_ptrs = NULL;
	buffer->err_msg = NULL;
	buffer->std_in = dup(STDIN_FILENO);
	buffer->std_out = dup(STDOUT_FILENO);
	buffer->exit_status = 0;
	buffer->envp = NULL;
	buffer->is_child = FALSE;
	if (buffer->std_in == -1 || buffer->std_out == -1)
		clean_and_exit(FUNC_ERROR, buffer);
	ft_bzero(&buffer->ctrl_c, sizeof(buffer->ctrl_c));
	ft_bzero(&buffer->ctrl_back_slash, sizeof(buffer->ctrl_back_slash));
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

void	 loop(t_buffer *buffer)
{
	char	*line;

	while (1)
	{
		g_signal = 0;
		buffer->is_pipe = FALSE;
		define_signals(buffer, INTERACTIVE);
		line = readline("minishell> ");
		if (g_signal == 130)
			buffer->exit_status = g_signal;
		if (line == NULL)
			b_exit(buffer, NULL);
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
		buffer->exit_status = 0;
		// print_cmd_lst(buffer->cmd_list);
		if (buffer->exit_status == SYNTAX_ERROR)
			continue;
		executor(buffer);
		// printf("Exit status: %d\n", buffer->exit_status);
		clean_and_exit(NOT_EXIT, buffer);
		free(line);
	}
}

void	backup_env_vars(t_buffer	*buffer)
{
	t_env	*var;

	buffer->backup_env_list = NULL;
	var = get_env(buffer, "HOME");
	// printf("%s\n", var->value);
	add_new_env(buffer, ft_strdup("HOME"), ft_strdup(var->value), var->string);
}

int	main(int argc, char *argv[], char *envp[])
{
	t_buffer	buffer;

	if (argc > 2)
		return (printf("minishell: too many arguments\n"), 0);
	init_buffer(&buffer);
	if (argc > 1)
		clean_and_exit(ERROR, &buffer);
	(void)argv;
	clone_environment(envp, &buffer);
	backup_env_vars(&buffer);
	loop(&buffer);
	return (0);
}
