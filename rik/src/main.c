/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/19 19:14:32 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
		 	return (free(line), 1);//look into handling of exit in bash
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
	t_command	command_lst;
	t_buffer	buffer;

	buffer.cmd_list = &command_lst;
	buffer.lexer_list = NULL;
	buffer.lex_ptrs = NULL;
	buffer.env_list = NULL;
	clone_environment(envp, &buffer);
	loop(&buffer);

}
