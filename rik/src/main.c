/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/10 16:10:26 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"


void	free_all(t_command_table *command_table, t_lexer *lex_lst, char	*line)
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
		free(line);
		command_table->commands_lst = NULL;
		lex_lst = NULL;
		line = NULL;

}

/*
	fix memleak still
*/
int	loop(t_command_table *command_table, t_lexer *lex_lst)
{
	char	*line;

	while (1)
	{
		line = readline("Minishell>");
		if (line)
			add_history(line);
		lex_lst = lexer(line);
		print_lex(lex_lst);

		if (ft_strncmp(lex_lst->word, "exit", 4) == 0)
		 	break;
		parser(command_table, lex_lst);
		print_cmd_lst(command_table->commands_lst);
		free_all(command_table, lex_lst, line);
	}
	return (0);
	// parser(cmd_table, tokens);

	// exec(cmd_table);
}

int main(void)
{
	t_command_table command_table;

	t_lexer	*lex_lst;

	loop(&command_table, lex_lst);

}
