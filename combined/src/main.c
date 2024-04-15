/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/01 19:15:59 by alpetukh          #+#    #+#             */
/*   Updated: 2024/04/15 11:43:43 by rikverhoeve      ###   ########.fr       */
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
	free_cmd_list(buffer);
	free_lex_ptrs(buffer);
	if (buffer->starting_cmd_of_group_ptr_array != NULL)
	{
		free(buffer->starting_cmd_of_group_ptr_array);
		buffer->starting_cmd_of_group_ptr_array = NULL;
	}
	buffer->lexer_list = NULL;
	if (buffer->std_in != -1 && code != NOT_EXIT)
		close(buffer->std_in);
	if (buffer->std_out != -1 && code != NOT_EXIT)
		close(buffer->std_out);
	if (buffer->pipefd_in > 0)
		close(buffer->pipefd_in);
	buffer->err_msg = NULL;
	if (code >= 0)
		exit(code);
	else if (code == EXIT_BUILTIN)
		exit(buffer->exit_status);
}

void	init_buffer(t_buffer *buffer)
{
	buffer->env_list = NULL;
	buffer->backup_env_list = NULL;
	buffer->lexer_list = NULL;
	buffer->cmd_list = NULL;
	buffer->lex_ptrs = NULL;
	buffer->err_msg = NULL;
	buffer->std_in = dup(STDIN_FILENO);
	buffer->std_out = dup(STDOUT_FILENO);
	buffer->pipefd_in = 0;
	buffer->exit_status = 0;
	buffer->exit_status_saved = 0;
	buffer->envp = NULL;
	buffer->starting_cmd_of_group_ptr_array = NULL;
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

// void	test_operators(t_command *cmd)
// {
// 	cmd->operator = NO_OPERATOR;
// 	cmd->parenthesis_len = 0;
// 	cmd = cmd->next;
// 	cmd->operator = AND_OPERATOR;
// 	cmd->parenthesis_len = 0;
// 	cmd = cmd->next;
// 	cmd->operator = PIPE;
// 	cmd->parenthesis_len = 0;
// 	cmd = cmd->next;
// 	cmd->operator = OR_OPERATOR;
// 	cmd->parenthesis_len = 0;
// }

void	loop(t_buffer *buffer)
{
	char	*line;

	while (1)
	{
		g_signal = 0;
		buffer->is_pipe = FALSE;
		define_signals(buffer, INTERACTIVE);
		line = readline("minishell> ");
		if (g_signal == 130)
			buffer->exit_status_saved = g_signal;
		if (line == NULL)
			b_exit(buffer, NULL);
		else if (*line == '\0')
		{
			free(line);
			continue ;
		}
		add_history(line);
		buffer->exit_status = 0;
		if (lexer(line, buffer) == ERROR)
			continue;
		// print_lex(buffer->lexer_list);
		parser(&buffer->cmd_list, &buffer->lexer_list, buffer);
		// printf("index = %d\n", buffer->starting_cmd_of_groups_index);
		// print_cmd_lst(buffer->cmd_list);
		// test_operators(buffer->cmd_list);
		if (buffer->exit_status != SYNTAX_ERROR)
			executor(buffer);
		buffer->exit_status_saved = buffer->exit_status;
		// printf("Exit status: %d\n", buffer->exit_status);
		clean_and_exit(NOT_EXIT, buffer);
		free(line);
	}
}

int	main(int argc, char *argv[], char *envp[])
{
	t_buffer	buffer;

	(void)argv;
	if (argc > 1)
		return (printf("minishell: too many arguments\n"), 1);
	init_buffer(&buffer);
	clone_environment(envp, &buffer);
	loop(&buffer);
	return (0);
}
