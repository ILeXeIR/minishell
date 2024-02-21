/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/01 19:15:59 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/21 20:19:05 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

void	clean_and_exit(t_exit_code code, t_buffer *buffer)
{
	if (code > 0)
		print_error(code, buffer->err_msg);
	free_env_list(buffer);
	// free_lexer_list(buffer);
	// free_cmd_list(buffer);
	if (buffer->std_in != -1)
		close(buffer->std_in);
	if (buffer->std_out != -1)
		close(buffer->std_out);
	if (buffer->err_msg != NULL)
		free(buffer->err_msg);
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
	if (buffer->std_in == -1 || buffer->std_out == -1)
		clean_and_exit(FUNC_ERROR, buffer);
}

static void	free_array(char **array)
{
	int	i;

	if (array == NULL)
		return ;
	i = 0;
	while (array[i] != NULL)
		free(array[i++]);
	free(array);
}

void	test_parse_input(char *input, t_buffer *buffer)
{
	int		x;
	char	**args;

	if (input == NULL || ft_strncmp(input, "exit", 5) == 0)
		b_exit(input);
	else if (ft_strncmp(input, "env", 4) == 0)
		b_env(buffer);
	else if (ft_strncmp(input, "pwd", 4) == 0)
		b_pwd();
	else if (ft_strncmp(input, "cd ", 3) == 0)
		b_cd(input + 3, buffer);
	else if (ft_strncmp(input, "echo ", 5) == 0)
	{
		input += 5;
		x = 1;
		while (ft_strncmp(input, "-n ", 3) == 0)
		{
			input += 3;
			x = 0;
		}
		args = ft_split(input, ' ');
		b_echo(x, args);
		free_array(args);
	}
	else if (ft_strncmp(input, "export ", 7) == 0)
	{
		input += 7;
		args = ft_split(input, ' ');
		b_export(buffer, args);
		free_array(args);
	}
	else if (ft_strncmp(input, "unset ", 6) == 0)
	{
		input += 6;
		args = ft_split(input, ' ');
		b_unset(buffer, args);
		free_array(args);
	}
}

int	main(int argc, char *argv[], char *envp[])
{
	char		*input;
	t_buffer	buffer;
	// int			std_in_out[2];

	init_buffer(&buffer);
	if (argc > 1)
		clean_and_exit(ERROR, &buffer);
	(void)argv;
	clone_environment(envp, &buffer);
	while (1)
	{
		input = readline("minishell> ");
		if (input != NULL && *input != '\0')
			add_history(input);
		test_parse_input(input, &buffer);
		free(input);
	}
	return (0);
}
