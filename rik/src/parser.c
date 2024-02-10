/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 16:01:42 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/10 16:44:14 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	error_message(int error_type, char *word)
{
	printf("Minishell: syntax error near '%s'\n", word);
}

#define SYNTAX_ERROR 999

int	cmd_args_size(t_lexer	*lex_node)
{
	int	i;

	if (lex_node == NULL)
		return (0);
	i = 0;
	while (lex_node->token_type == WORD)
	{
		// write(1, "hoi3.3\n", 7);
		// exit(0);
		lex_node = lex_node->next;
		if (lex_node == NULL)
			break;
		i++;
	}
	return (i);
}

void	print_cmd_lst(t_commands	*cmd_lst)
{
	t_commands	*current_cmd;
	t_lexer		*current_redir;
	int			i;

	current_cmd = cmd_lst;
	while (current_cmd != NULL)
	{
		if (current_cmd->arguments == NULL)
			return ;
		if (current_cmd->redirections_lst == NULL)
			return ;
		i = 0;
		printf("CMD:\targs=\t<", current_cmd->arguments);
		while (current_cmd->arguments[i] != NULL)
		{
			printf("%s ", current_cmd->arguments[i]);
			i++;
		}
		printf("%s>", current_cmd->arguments[i]);
		printf("\tredir=\t<");
		current_redir = current_cmd->redirections_lst;
		while (current_redir != NULL)
		{
			printf("%s ", current_redir->word);
			current_redir = current_redir->next;
		}
		printf("%s>", current_redir);
		current_cmd = current_cmd->next;
		printf("\n");
	}
}

// void init_redir_lst(t_lexer	*redir_lst)
// {
// 	if (redir_lst == NULL)
// 	{

// 	}
// }

void	move_lexnode_to_redir_lst(t_lexer	**redir_cur, t_lexer	**lex_current)
{
	if (*redir_cur == NULL)
		*redir_cur = *lex_current;
	else
	{
		(*redir_cur)->next = *lex_current;
		(*redir_cur) = (*redir_cur)->next;
	}
	// printf("word = %s\n", (*lex_current)->word);
	(*lex_current) = (*lex_current)->next;
	(*redir_cur)->next = NULL;
}

void parser(t_command_table *command_table, t_lexer	*lex_current)
{
	t_commands	*current_cmd;

	command_table->commands_lst = cmd_lstnew(NULL, 0);
	current_cmd = command_table->commands_lst;
	while (lex_current != NULL)
	{
		printf("token = %d, word = %s\n", lex_current->token_type, lex_current->word);
		// print_lex(current_cmd->redirections_lst);
		// print_lex(lex_current);

		if (lex_current->token_type == IN || lex_current->token_type == OUT)
		{
			write(1, "hoi1\n", 5);
			if (lex_current->token_type == OUT)
				current_cmd->nbr_of_out_directions++;
			printf("word = %s\n", lex_current->word);

			move_lexnode_to_redir_lst(&current_cmd->redirections_lst, &lex_current);

			printf("word = %s\n", lex_current->word);

			if (lex_current->token_type != WORD)
				return (error_message(SYNTAX_ERROR, lex_current->word));
			else
			{
				current_cmd->redirections_lst->next = lex_current;
				// current_cmd->redirections_lst = redir_cur->next;
				
				// printf("word = %s\n", (*lex_current)->word);
				lex_current = lex_current->next;
				current_cmd->redirections_lst->next->next = NULL;
			}
				// move_lexnode_to_redir_lst(&current_cmd->redirections_lst, &lex_current);

			printf("word = %p\n", lex_current);
		}
		else if (lex_current->token_type == WORD)
		{
			int	i = 0;
			write(1, "hoi2\n", 5);

			current_cmd->arguments = malloc(sizeof(char *) * (cmd_args_size(lex_current) + 2));
			write(1, "hoi3\n", 5);

			while (i < cmd_args_size(lex_current) + 2)
			{
				current_cmd->arguments[i] = NULL;
				write(1, "hoi4\n", 5);
				i++;
			}
			i = 0;
			while (lex_current->token_type == WORD)
			{
				current_cmd->arguments[i] = lex_current->word;
				lex_current = lex_current->next;
				if (lex_current == NULL)
					break;
				write(1, "hoi6\n", 5);

				i++;
			}
		}
		else if (lex_current->token_type == PIPE)
		{
			if (current_cmd->arguments == NULL)
				return (error_message(SYNTAX_ERROR, lex_current->word));
			current_cmd->next = cmd_lstnew(NULL, 0);
			// lex_lstadd_back(&current_cmd->redirections_lst, lex_current);
			lex_current = lex_current->next;
			current_cmd = current_cmd->next;
		}
		print_cmd_lst(current_cmd);
	}
}