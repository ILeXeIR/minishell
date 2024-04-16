/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: rikverhoeven <rikverhoeven@student.42.f      +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/01 19:15:59 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/04/16 20:44:09 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal = 0;

static void	init_buffer(t_buffer *buffer)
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

static char	*read_input(t_buffer *buffer)
{
	char	*line;

	line = readline("minishell> ");
	if (g_signal == 130)
		buffer->exit_status_saved = g_signal;
	if (line == NULL)
		b_exit(buffer, NULL);
	else if (*line == '\0')
	{
		free(line);
		return ("\0");
	}
	return (line);
}

static void	loop(t_buffer *buffer)
{
	char	*line;

	while (1)
	{
		g_signal = 0;
		buffer->is_pipe = FALSE;
		define_signals(buffer, INTERACTIVE);
		line = read_input(buffer);
		if (*line == '\0')
			continue ;
		add_history(line);
		buffer->exit_status = 0;
		if (lexer(line, buffer) == ERROR)
			continue ;
		// print_lex(buffer->lexer_list);
		parser(&buffer->cmd_list, &buffer->lexer_list, buffer);
		// printf("index = %d\n", buffer->starting_cmd_of_groups_index);
		// print_cmd_lst(buffer->cmd_list);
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
	{
		ft_putstr_fd("minishell: too many arguments\n", 2);
		return (1);
	}
	init_buffer(&buffer);
	clone_environment(envp, &buffer);
	loop(&buffer);
	return (0);
}
