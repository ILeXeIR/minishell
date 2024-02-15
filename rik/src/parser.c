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

#define SYNTAX_ERROR -9
#define EXIT -10

/*
	token after IN or OUT should be a WORD(file)
*/
static int	try_in_out_token(t_commands	**current_cmd, t_lexer	**lex_current)
{
	if (*lex_current == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == IN || (*lex_current)->token_type == OUT)
	{
		if ((*lex_current)->token_type == OUT)
			(*current_cmd)->nbr_of_out_directions++;
		lexnode_to_redir_lst(&(*current_cmd)->redirections_lst, lex_current);
		if ((*lex_current)->token_type != WORD)
			return (error_message(SYNTAX_ERROR, (*lex_current)->word), SYNTAX_ERROR);
		else
			lexnode_to_redir_lst(&(*current_cmd)->redirections_lst, lex_current);
	}
	return (0);
}


static int	init_cmd(t_commands	**current_cmd, t_lexer	**lex_current)
{
	int	i;

	(*current_cmd)->arg_index = 0;
	(*current_cmd)->arguments = malloc(sizeof(char *) * (t_lexer_size((*lex_current)) + 2));
	if (!(*current_cmd)->arguments)
		return (1);
	i = 0;
	while (i < t_lexer_size((*lex_current)) + 2)
	{
		(*current_cmd)->arguments[i] = NULL;
		i++;
	}
	return (0);
}

static int	try_word_token(t_commands	**current_cmd, t_lexer	**lex_current)
{
	int	*i;

	i = &(*current_cmd)->arg_index;
	if (*lex_current == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == WORD)
	{
		if ((*current_cmd)->arguments == NULL)
			init_cmd(current_cmd, lex_current);
		while ((*lex_current)->token_type == WORD)
		{
			(*current_cmd)->arguments[*i] = (*lex_current)->word;
			(*lex_current) = (*lex_current)->next;
			if ((*lex_current) == NULL)
				break;
			(*i)++;
		}
	}
	return (0);
}

static int	try_pipe_token(t_commands	**current_cmd, t_lexer	**lex_current)
{
	if ((*lex_current) == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == PIPE)
	{
		if ((*current_cmd)->arguments == NULL)
			return (error_message(SYNTAX_ERROR, (*lex_current)->word), SYNTAX_ERROR);
		(*current_cmd)->next = cmd_lstnew(NULL, 0);
		(*lex_current) = (*lex_current)->next;
		(*current_cmd) = (*current_cmd)->next;
	}
	return (0);
}

/*
	returns when it reaches end of lex nodes or when syntax error occurs.

	A better way to handle errors(for example in status variable)is still needed,
	also for later use
*/
void parser(t_command_table *command_table, t_lexer	*lex_current)
{
	t_commands	*current_cmd;

	command_table->commands_lst = cmd_lstnew(NULL, 0);
	current_cmd = command_table->commands_lst;
	while (lex_current != NULL)
	{
		if (try_in_out_token(&current_cmd, &lex_current) < 0)
			return ;
		else if (try_word_token(&current_cmd, &lex_current) < 0)
			return ;
		else if (try_pipe_token(&current_cmd, &lex_current) < 0)
			return ;
	}
}
//printf("token = %d, word = %s\n", lex_current->token_type, lex_current->word);
// print_lex(current_cmd->redirections_lst);
// print_lex(lex_current);