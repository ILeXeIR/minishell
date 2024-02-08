/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 15:14:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/08 15:22:41 by rverhoev         ###   ########.fr       */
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

int main(void)
{
	t_command command_table;

	t_lexer	*lex_lst;

	// init_tokens(&tokens);

	char *line = readline("Minishell>");

	lex_lst = lexer(line);

	print_lex(lex_lst);

	// printf("%s\n", lex_lst->word);

	// parser(cmd_table, tokens);

	// exec(cmd_table);
}
