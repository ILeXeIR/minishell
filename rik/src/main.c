/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rik <rik@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/09 12:06:08 by rik              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_lex(t_lexer	*lex_lst)
{
	t_lexer	*lex_current;

	lex_current = lex_lst;
	while (lex_current != NULL)
	{
		printf("<%s>", lex_current->word);
		lex_current = lex_current->next;
	}
	printf("\n");
}

int	loop(t_command *command_table, t_lexer	*lex_lst)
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
	}
	return (0);
	// parser(cmd_table, tokens);

	// exec(cmd_table);
}

int main(void)
{
	t_command command_table;

	t_lexer	*lex_lst;

	loop(&command_table, lex_lst);

}
