/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/16 14:45:52 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_all(t_command *command_lst, t_lexer *lex_lst, char	*line)
{
		// int i = 0;
		(void)command_lst;
		(void)lex_lst;
		// uintptr_t *ptr_array = (uintptr_t *)*lex_lst->ptr_to_ptr_array;
		// while(ptr_array[i] != (uintptr_t)NULL)
		// {
		// 	free((void *)ptr_array[i]);
		// 	ptr_array[i] = (uintptr_t)NULL;
		// 	i++;
		// }
		// free(ptr_array);
		free(line);
		command_lst = NULL;
		lex_lst = NULL;
		line = NULL;
}

/*
	fix memleak still
*/
int	loop(t_command *command_lst, t_lexer *lex_lst)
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
		parser(&command_lst, &lex_lst);
		print_cmd_lst(command_lst);
		// print leftover
		print_lex(lex_lst);
		free_all(command_lst, lex_lst, line);
	}
	return (0);
	// parser(cmd_table, tokens);
	// exec(cmd_table);
}

int main(void)
{
	t_command	command_lst;
	t_lexer		*lex_lst;

	lex_lst = NULL;
	loop(&command_lst, lex_lst);

}
