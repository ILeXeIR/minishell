/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 16:01:42 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/26 16:22:12 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

#define SYNTAX_ERROR -9
#define EXIT -10
#define SUCCESS 0

static int	move_in_out_nodes2(t_lexer	**redir_lst, t_lexer	**lex_current)
{
	if ((*lex_current)->next == NULL)
		return (error_message(SYNTAX_ERROR, (*lex_current)->word), SYNTAX_ERROR);
	else if ((*lex_current)->next->token_type != WORD)
		return (error_message(SYNTAX_ERROR, (*lex_current)->word), SYNTAX_ERROR);
	else
	{
		(*lex_current)->word = (*lex_current)->next->word;
		(*lex_current)->next->word = NULL;
		lexnode_to_redir_lst(redir_lst, lex_current);
		*lex_current = (*lex_current)->next;
	}
	return (SUCCESS);
}

static int	move_in_out_nodes(t_lexer	**redir_lst, t_lexer	**lex_current)
{
	*lex_current = (*lex_current)->next;
	// lexnode_to_redir_lst(redir_lst, lex_current);
	if ((*lex_current)->token_type != WORD)
		return (error_message(SYNTAX_ERROR, (*lex_current)->word), SYNTAX_ERROR);
	else
		lexnode_to_redir_lst(redir_lst, lex_current);
	return (SUCCESS);
}

/*
	token after IN or OUT should be a WORD(file)
*/
static int	try_in_out_token(t_command	**current_cmd, t_lexer	**lex_current)
{
	int	status;

	if (*lex_current == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == IN || (*lex_current)->token_type == HEREDOC)
		status = move_in_out_nodes2(&(*current_cmd)->in_lst, lex_current);
	else if ((*lex_current)->token_type == OUT || (*lex_current)->token_type == APPEND)
		status = move_in_out_nodes2(&(*current_cmd)->out_lst, lex_current);
	return (0);
}

static	void	(*find_builtin(t_lexer *try_arg))()
{
	void	*ptr_array[7][2] = {
		{"echo", b_echo},
		{"cd", b_cd},// too many?=no execute
		{"pwd", b_pwd},// too many?=no execute
		{"export", b_export},
		{"unset", b_unset},
		{"env", b_env},
		{"exit", b_exit}// 1st arg numeric?=warning too many?=no execute
	};
	int		i;

	i = 0;
	while (i < 7)
	{
		if (ft_strcmp(ptr_array[i][0], try_arg->word) == 0)
			return (ptr_array[i][1]);
		i++;
	}
	return (NULL);
}

static int	try_word_token(t_command	**current_cmd, t_lexer	**lex_current)
{
	static int	i;
	t_lexer		*tmp;

	if (*lex_current == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == WORD)
	{
		(*current_cmd)->builtin = find_builtin((*lex_current));
		while ((*lex_current)->token_type == WORD)
		{
			tmp = *lex_current;
			*lex_current = (*lex_current)->next;
			tmp->next = NULL;
			lex_lstadd_back(&(*current_cmd)->arg_lst,  tmp);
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
		if ((*current_cmd)->arg_lst == NULL)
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