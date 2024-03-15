/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/01 19:15:59 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/03/15 19:15:03 by alpetukh      ########   odam.nl         */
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
	if (code != NOT_EXIT)
		free_env_list(buffer);
	free_cmd_list(buffer);
	free_lex_ptrs(buffer);
	buffer->lexer_list = NULL;
	if (buffer->std_in != -1 && code != NOT_EXIT)
		close(buffer->std_in);
	if (buffer->std_out != -1 && code != NOT_EXIT)
		close(buffer->std_out);
	buffer->err_msg = NULL; // No need to free it?
	if (code >= 0)
		exit(code);
}

void	ctrl_c_handler(int signum)
{
	g_signal = 130;
	printf("^C");
}

void	ctrl_backslash_handler(int signum)
{
	g_signal = 131;
}

void	ctrl_c_handler_inter(int signum)
{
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

void	loop(t_buffer *buffer)
{
	char		*line;

	while (1)
	{
		g_signal = 0;
		define_signals(buffer, INTERACTIVE);
		line = readline("minishell> ");
		if (g_signal == 130)
			buffer->exit_status = g_signal;
		if (line == NULL)
			clean_and_exit(FUNC_ERROR, buffer); // maybe should call 'exit'
		if (*line == '\0')
		{
			free(line);
			continue ;
		}
		add_history(line);
		lexer(line, buffer);
		parser(&buffer->cmd_list, &buffer->lexer_list);
		buffer->exit_status = 0;
		executor(buffer);
		printf("Exit status: %d\n", buffer->exit_status);
		clean_and_exit(NOT_EXIT, buffer);
		free(line);
	}
}

int	main(int argc, char *argv[], char *envp[])
{
	t_buffer	buffer;

	init_buffer(&buffer);
	if (argc > 1)
		clean_and_exit(ERROR, &buffer);
	(void)argv;
	clone_environment(envp, &buffer);
	loop(&buffer);
	return (0);
}

// void	test_parse_input(char *input, t_buffer *buffer)
// {
// 	int		x;
// 	char	**args;

// 	if (input == NULL || ft_strncmp(input, "exit", 5) == 0)
// 		b_exit(input);
// 	else if (ft_strncmp(input, "env", 4) == 0)
// 		b_env(buffer);
// 	else if (ft_strncmp(input, "pwd", 4) == 0)
// 		b_pwd();
// 	else if (ft_strncmp(input, "cd ", 3) == 0)
// 		b_cd(input + 3, buffer);
// 	else if (ft_strncmp(input, "echo ", 5) == 0)
// 	{
// 		input += 5;
// 		x = 1;
// 		while (ft_strncmp(input, "-n ", 3) == 0)
// 		{
// 			input += 3;
// 			x = 0;
// 		}
// 		args = ft_split(input, ' ');
// 		b_echo(x, args);
// 		free_array(args);
// 	}
// 	else if (ft_strncmp(input, "export ", 7) == 0)
// 	{
// 		input += 7;
// 		args = ft_split(input, ' ');
// 		b_export(buffer, args);
// 		free_array(args);
// 	}
// 	else if (ft_strncmp(input, "unset ", 6) == 0)
// 	{
// 		input += 6;
// 		args = ft_split(input, ' ');
// 		b_unset(buffer, args);
// 		free_array(args);
// 	}
// }

// void	print_lex(t_lexer *lex_lst)
// {
// 	t_lexer	*lex_current;

// 	lex_current = lex_lst;
// 	while (lex_current != NULL)
// 	{
// 		if (lex_current->token_type == PIPE)
// 			printf("<PIPE>");
// 		else if (lex_current->token_type == IN)
// 			printf("<IN>");
// 		else if (lex_current->token_type == OUT)
// 			printf("<OUT>");
// 		else if (lex_current->token_type == HEREDOC)
// 			printf("<HEREDOC>");
// 		else if (lex_current->token_type == APPEND)
// 			printf("<APPEND>");
// 		else
// 			printf("<%s>", lex_current->word);
// 		lex_current = lex_current->next;
// 	}
// 	printf("\n");
// }

// void	print_lex2(t_lexer *lex)
// {
// 	while (lex != NULL)
// 	{
// 		printf("{%s<%d>}", lex->word, (int)lex->token_type);
// 		lex = lex->next;
// 	}
// 	printf("\n");
// }

// void	print_cmd_lst(t_command	*cmd_lst)
// {
// 	t_command	*current_cmd;
// 	t_lexer		*current_cmd_arg;
// 	t_lexer		*current_out;
// 	t_lexer		*current_in;

// 	current_cmd = cmd_lst;
// 	while (current_cmd != NULL)
// 	{
// 		printf("CMD:\targs=[");
// 		current_cmd_arg = current_cmd->arg_lst;
// 		while (current_cmd_arg != NULL)
// 		{
// 			printf("{%s<%d>}", current_cmd_arg->word, (int)current_out->token_type);
// 			current_cmd_arg = current_cmd_arg->next;
// 		}
// 		printf("]");
// 		printf("\tout lst=[");
// 		current_out = current_cmd->out_lst;
// 		while (current_out != NULL)
// 		{
// 			printf("{%s<%d>}", current_out->word, (int)current_out->token_type);
// 			current_out = current_out->next;
// 		}
// 		printf("]");
// 		printf("\tin lst=[");
// 		current_in = current_cmd->in_lst;
// 		while (current_in != NULL)
// 		{
// 			printf("{%s<%d>}", current_in->word, (int)current_out->token_type);
// 			current_in = current_in->next;
// 		}
// 		printf("]\n");
// 		current_cmd = current_cmd->next;
// 	}
// }

// int	main(int argc, char *argv[], char *envp[])
// {
// 	char		*input;
// 	t_buffer	buffer;

// 	init_buffer(&buffer);
// 	if (argc > 1)
// 		clean_and_exit(ERROR, &buffer);
// 	(void)argv;
// 	clone_environment(envp, &buffer);
// 	while (1)
// 	{
// 		input = readline("minishell> ");
// 		if (input != NULL && *input != '\0')
// 			add_history(input);
// 		// test_parse_input(input, &buffer);
// 		lexer(input, &buffer);
// 		// print_lex(buffer.lexer_list);
// 		parser(&buffer.cmd_list, &buffer.lexer_list);
// 		// printf("ARGS: ");
// 		// print_lex2(buffer.cmd_list->arg_lst);
// 		// printf("IN: ");
// 		// print_lex2(buffer.cmd_list->in_lst);
// 		// printf("OUT: ");
// 		// print_lex2(buffer.cmd_list->out_lst);
// 		// print_cmd_lst(buffer.cmd_list);
// 		executor(&buffer);
// 		printf("Exit status: %d\n", buffer.exit_status);
// 		clean_and_exit(NOT_EXIT, &buffer);
// 		free(input);
// 	}
// 	return (0);
// }
