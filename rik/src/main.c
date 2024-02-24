/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/22 17:43:51 by rikverhoeve      ###   ########.fr       */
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
}

int	loop(t_buffer	*buffer)
{
	char	*line;

	while (1)
	{
		line = readline("Minishell>");
		if (!line)
		{
			return (free(line), free_env_list(buffer), 1);
		}
		add_history(line);
		if (ft_strcmp(line, "exit") == 0)
		 	return (free(line), free_env_list(buffer), 1);
		lexer(line, buffer);
		print_lex(buffer->lexer_list);
		parser(&buffer->cmd_list, &buffer->lexer_list);
		print_cmd_lst(buffer->cmd_list);
		free_all(buffer, line);
	}
	return (0);
}
// print leftover
// print_lex_ptrs(buffer->lex_ptrs);

#include <stdio.h>
#include <signal.h>

void handler(int signum)
{
	g_signal = signum;
	ft_putstr_fd("\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	init_signals()
{
	struct sigaction	ctrl_c;

	ft_memset(&ctrl_c, 0, sizeof(ctrl_c));
	ctrl_c.sa_handler = handler;
	if (sigaction(SIGINT, &ctrl_c, NULL) == -1)
	{
		perror("sigaction");
		exit(0);
	}
}

int main(int argc, char *argv[], char *envp[])
{
	t_buffer			buffer;

	init_signals();
	init_buffer(&buffer);
	clone_environment(envp, &buffer);
	loop(&buffer);
}
