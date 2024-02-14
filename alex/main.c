/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/01 19:15:59 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/14 20:03:07 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_error(int code)
{
	if (code == 1)
		ft_putstr_fd("minishell: too many arguments", 2);
	ft_putstr_fd("\n", 2);
}

void	clean_and_exit(int code, t_env **env_list)
{
	if (code > 0)
		print_error(code);
	if (env_list != NULL)
		free_env_list(env_list);
	exit(code);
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

void	test_parse_input(char *input, t_env **env_list)
{
	int		x;
	char	**args;

	if (input == NULL || ft_strncmp(input, "exit", 5) == 0)
		b_exit(input);
	else if (ft_strncmp(input, "env", 4) == 0)
		b_env(env_list);
	else if (ft_strncmp(input, "pwd", 4) == 0)
		b_pwd();
	else if (ft_strncmp(input, "cd ", 3) == 0)
		b_cd(input + 3, env_list);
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
		b_export(env_list, args);
		free_array(args);
	}
	else if (ft_strncmp(input, "unset ", 6) == 0)
	{
		input += 6;
		args = ft_split(input, ' ');
		b_unset(env_list, args);
		free_array(args);
	}
}

int	main(int argc, char *argv[], char *envp[])
{
	char	*input;
	t_env	*env_list;

	if (argc > 1)
		clean_and_exit(1, NULL);
	(void)argv;
	clone_environment(envp, &env_list);
	while (1)
	{
		input = readline("minishell>");
		if (input != NULL && *input != '\0')
			add_history(input);
		test_parse_input(input, &env_list);
		free(input);
	}
	return (0);
}
