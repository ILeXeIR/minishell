/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/21 13:45:09 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_buffer(t_buffer *buffer)
{
	buffer->env_list = NULL;
	buffer->lexer_list = NULL;
	buffer->cmd_list = NULL;
	buffer->err_msg = NULL;
	buffer->lex_ptrs = NULL;
}

/*
	fix memleak still
*/
int	loop(t_buffer	*buffer)
{
	char	*line;

	while (1)
	{
		line = readline("Minishell>");
		if (line)
			add_history(line);
		else
			continue;
		if (ft_strcmp(line, "exit") == 0)
		 	return (free(line), free_env_list(buffer), 1);//look into handling of exit in bash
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

int main(int argc, char *argv[], char *envp[])
{
	t_buffer	buffer;

	init_buffer(&buffer);
	clone_environment(envp, &buffer);
	loop(&buffer);
}
