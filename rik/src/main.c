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

void	print_lex(t_lexer	*lex_lst)
{
	t_lexer	*lex_current;

	lex_current = lex_lst;
	while (lex_current != NULL)
	{
		if (lex_current->token_type == PIPE)
			printf("<PIPE>");
		else if (lex_current->token_type == IN)
			printf("<IN>");
		else if (lex_current->token_type == OUT)
			printf("<OUT>");
		else if (lex_current->token_type == HEREDOC)
			printf("<HEREDOC>");
		else if (lex_current->token_type == APPEND)
			printf("<APPEND>");
		else
			printf("<%s>", lex_current->word);
		lex_current = lex_current->next;
	}
	printf("\n");
}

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

		// if (ft_strncmp(lex_lst->word, "exit", 4) == 0)
		// 	break;
		parser(command_table, lex_lst);
		

		free(line);
		command_table->commands_lst = NULL;
		lex_lst = NULL;
		line = NULL;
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
