/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/28 20:33:57 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal;

void	init_buffer(t_buffer *buffer)
{
	buffer->env_list = NULL;
	buffer->lexer_list = NULL;
	buffer->cmd_list = NULL;
	buffer->err_msg = NULL;
	buffer->lex_ptrs = NULL;
	buffer->std_in = dup(STDIN_FILENO);
	buffer->std_out = dup(STDOUT_FILENO);
	if (buffer->std_in == -1 || buffer->std_out == -1)
		clean_and_exit(FUNC_ERROR, buffer);
}

int	loop(t_buffer	*buffer)
{
	char	*line;

	while (1)
	{
		// printf("aaaa\n");
		line = readline("Minishell>");
		if (!line)
			return (free(line), free_env_list(buffer), 1);
		else if (*line == '\0')
		{
			free(line);
			continue;
		}
		add_history(line);
		lexer(line, buffer);
		print_lex(buffer->lexer_list);
		printf("\n");
		parser(&buffer->cmd_list, &buffer->lexer_list);
		print_cmd_lst(buffer->cmd_list);
		executor(buffer);
		free(line);
		line = NULL;
		clean_and_exit(NOT_EXIT, buffer);
	}
	return (0);
}
// print leftover
// print_lex_ptrs(buffer->lex_ptrs);

#include <stdio.h>
#include <signal.h>

void ctrl_backslash_handler(int signum)
{
	// g_signal = signum;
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
	// if (fork() == 0)
	// {
	// 	write(1, "", 1);
	// 	exit(0);
	// }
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

int main(int argc, char *argv[], char *envp[])
{
	t_buffer			buffer;

	(void)argv;
	init_signals();
	init_buffer(&buffer);
	clone_environment(envp, &buffer);
	loop(&buffer);
}


/*
	references

	signals:
	https://en.wikipedia.org/wiki/Signal_(IPC)
	https://www.linkedin.com/pulse/parent-child-process-signal-synchronization-technique-minh-pham


*/