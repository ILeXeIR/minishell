/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/18 12:20:58 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_cmd_lst(t_command *command_lst)
{
	int 		i;
	t_command	*tmp;

	i = 0;
	while (command_lst != NULL)
	{
		tmp = command_lst;
		command_lst = command_lst->next;
		free(tmp);
	}

}
void	free_all(t_buffer	*buffer, char	*line)
{
		// int i = 0;
		// uintptr_t *ptr_array = (uintptr_t *)*lex_lst->ptr_to_ptr_array;
		// while(ptr_array[i] != (uintptr_t)NULL)
		// {
		// 	free((void *)ptr_array[i]);
		// 	ptr_array[i] = (uintptr_t)NULL;
		// 	i++;
		// }
		// free(ptr_array);
		free_cmd_lst(buffer->cmd_list);
		free_lex_ptrs(buffer->lex_ptrs);
		free(line);
		buffer->cmd_list = NULL;
		buffer->lexer_list = NULL;
		line = NULL;
}

/*
	fix memleak still
*/
int	loop(t_buffer	*buffer, t_command *command_lst)
{
	char		*line;

	while (1)
	{
		line = readline("Minishell>");
		if (line)
			add_history(line);
		else
			continue;
		buffer->lexer_list = lexer(line, buffer);
		print_lex(buffer->lexer_list);
		if (ft_strncmp(buffer->lexer_list->word, "exit", 4) == 0)
		 	return (free_lex_ptrs(buffer->lex_ptrs), free(line), 1);
		parser(&command_lst, &buffer->lexer_list);
		print_cmd_lst(command_lst);
		free_all(&buffer, line);
	}
	return (0);
}
// // print leftover
// print_lex_ptrs(buffer->lex_ptrs);

int main(void)
{
	t_command	command_lst;
	t_buffer	buffer;

	buffer.cmd_list = &command_lst;
	buffer.lexer_list = NULL;
	buffer.lex_ptrs = NULL;

	loop(&buffer, &command_lst);

}
