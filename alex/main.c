/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/01 19:15:59 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/08 19:17:20 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_error(int code)
{
	ft_putstr_fd("minishell: ", 2);
	if (code == 1)
		ft_putstr_fd("No arguments required", 2);
	ft_putstr_fd("\n", 2);
}

void	clean_and_exit(int code)
{
	print_error(code);
	exit(code);
}

void	test_parse_input(char *input, char *envp[])
{
	if (input == NULL || ft_strncmp(input, "exit", 5) == 0)
		b_exit(input);
	else if (ft_strncmp(input, "env", 4) == 0)
		b_env(envp);
	else if (ft_strncmp(input, "pwd", 4) == 0)
		b_pwd(envp);
}

int	main(int argc, char *argv[], char *envp[])
{
	char	*input;

	if (argc > 1)
		clean_and_exit(1);
	(void)argv;
	(void)envp;
	while (1)
	{
		input = readline("minishell>");
		if (input != NULL && *input != '\0')
			add_history(input);
		test_parse_input(input, envp);
		free(input);
	}
	return (0);
}
