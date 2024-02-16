/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 16:01:42 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/16 14:37:30 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

#define SYNTAX_ERROR -9
#define EXIT -10

/*
	token after IN or OUT should be a WORD(file)
*/
static int	try_in_out_token(t_command	**current_cmd, t_lexer	**lex_current)
{
	if (*lex_current == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == IN)
	{
		(*lex_current) = (*lex_current)->next;
		if ((*lex_current)->token_type != WORD)
			return (error_message(SYNTAX_ERROR, (*lex_current)->word), SYNTAX_ERROR);
		else
			lexnode_to_redir_lst(&(*current_cmd)->in_lst, lex_current);
	}
	else if ((*lex_current)->token_type == OUT)
	{
		(*lex_current) = (*lex_current)->next;
		if ((*lex_current)->token_type != WORD)
			return (error_message(SYNTAX_ERROR, (*lex_current)->word), SYNTAX_ERROR);
		else
			lexnode_to_redir_lst(&(*current_cmd)->out_lst, lex_current);
	}
	return (0);
}
// if ((*lex_current)->token_type == OUT)
// 	(*current_cmd)->nbr_of_out_directions++;

// static int	init_cmd(t_command	**current_cmd, t_lexer	**lex_current, int *i)
// {
// 	int	j;

// 	(*i) = 0;
// 	(*current_cmd)->arguments = malloc(sizeof(char *) * (cmd_lex_size((*lex_current)) + 2));
// 	if (!(*current_cmd)->arguments)
// 		return (1);
// 	// printf("heloo   %d\n", (cmd_lex_size((*lex_current)) + 2));
// 	j = 0;
// 	while (j < cmd_lex_size((*lex_current)) + 2)
// 	{
// 		(*current_cmd)->arguments[j] = NULL;
// 		j++;
// 	}
// 	return (0);
// }

static int	try_word_token(t_command	**current_cmd, t_lexer	**lex_current)
{
	static int	i;
	t_lexer		*tmp;

	if (*lex_current == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == WORD)
	{
		while ((*lex_current)->token_type == WORD)
		{
			tmp = *lex_current;
			*lex_current = (*lex_current)->next;
			tmp->next = NULL;
			lex_lstadd_back(&(*current_cmd)->cmd_arg,  tmp);
			if ((*lex_current) == NULL)
				break;
			i++;
		}
	}
	return (0);
}
// printf("hello2\n");
// if ((*current_cmd)->arguments == NULL)
// 	init_cmd(current_cmd, lex_current, &i);
// printf("hello3\n");
// (*current_cmd)->arguments[i] = (*lex_current)->word;
// i = &(*current_cmd)->arg_index;

static int	try_pipe_token(t_command	**current_cmd, t_lexer	**lex_current)
{
	if ((*lex_current) == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == PIPE)
	{
		if ((*current_cmd)->cmd_arg == NULL)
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
void parser(t_command **command_lst, t_lexer	**lex_lst)
{
	t_command	*current_cmd;
	t_lexer		*lex_current;
	
	*command_lst = cmd_lstnew(NULL, 0);
	current_cmd = *command_lst;
	lex_current = *lex_lst;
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