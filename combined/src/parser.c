/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 16:01:42 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/08 10:29:28 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	move_in_out_nodes2(t_lexer	**redir_lst, t_lexer	**lex_current)
{
	if ((*lex_current)->next == NULL)
	{
		return (error_message(SYNTAX_ERROR, NEW_LINE), SYNTAX_ERROR);
	}
	else if ((*lex_current)->next->token_type != WORD)
	{
		return (error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
	}
	else
	{
		(*lex_current)->word = (*lex_current)->next->word;
		(*lex_current)->next->word = NULL;
		lexnode_to_redir_lst(redir_lst, lex_current);
		*lex_current = (*lex_current)->next;
	}
	return (SUCCESS);
}

/*
	token after IN or OUT should be a WORD(file)
*/
static int	try_in_out_token(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	int	status;

	status = SUCCESS;
	if (*lex_current == NULL)
		return (EXIT);
	else if ((*lex_current)->token_type == IN || (*lex_current)->token_type == HEREDOC)
		status = move_in_out_nodes2(&(*current_cmd)->in_lst, lex_current);
	else if ((*lex_current)->token_type == OUT || (*lex_current)->token_type == APPEND)
		status = move_in_out_nodes2(&(*current_cmd)->out_lst, lex_current);
	if (status == SYNTAX_ERROR)
		buffer->exit_status = status;
	return (status);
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

static int	try_word_token(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	static int	i;
	t_lexer		*tmp;

	(void)buffer;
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
			lex_lstadd_back(&(*current_cmd)->arg_lst, tmp);
			if ((*lex_current) == NULL)
				break ;
			i++;
		}
	}
	return (SUCCESS);
}
// printf("hello2\n");
// if ((*current_cmd)->arguments == NULL)
// 	init_cmd(current_cmd, lex_current, &i);
// printf("hello3\n");
// (*current_cmd)->arguments[i] = (*lex_current)->word;
// i = &(*current_cmd)->arg_index;

static int	try_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current) == NULL)
		return (EXIT);



	return (SUCCESS);
}

static int	check_final_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	// if not ok, syntax error
}

/**
 * checks current token to see if it is either a PIPE or one of the 2 logic tokens; AND, OR
 * checks syntax error
 * sets 'logic type' of current command
 * builds new cmd
*/
static int	try_pipe_or_logic_token(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current) == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == PIPE || (*lex_current)->token_type == AND || (*lex_current)->token_type == OR)
	{
		if ((*lex_current)->next == NULL)
		{
			buffer->exit_status = SYNTAX_ERROR;
			return (error_message(SYNTAX_ERROR, NEW_LINE), SYNTAX_ERROR);
		}
		else if ((*current_cmd)->arg_lst == NULL || (*lex_current)->next->token_type != WORD)
		{
			buffer->exit_status = SYNTAX_ERROR;
			return (error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
		}
		(*current_cmd)->next = cmd_lstnew(NULL, NONE);
		(*current_cmd)->logic_type = (*lex_current)->token_type;
		(*current_cmd) = (*current_cmd)->next;
		(*lex_current) = (*lex_current)->next;
	}
	return (SUCCESS);
}

/*
	returns when it reaches end of lex nodes or when syntax error occurs.

	buffer->exit_status is set whenever syntaxerror, (and func/malloc error?)
*/
void	parser(t_command **command_lst, t_lexer	**lex_lst, t_buffer *buffer)
{
	t_command	*current_cmd;
	t_lexer		*lex_current;
	int			status;

	status = SUCCESS;
	*command_lst = cmd_lstnew(NULL, NONE);
	current_cmd = *command_lst;
	lex_current = *lex_lst;
	while (lex_current != NULL)
	{
		status = try_in_out_token(&current_cmd, &lex_current, buffer);
		if (status != SUCCESS)
			return;
		status = try_parenthesis(&current_cmd, &lex_current, buffer);
		if (status != SUCCESS)
			return;
		status = try_word_token(&current_cmd, &lex_current, buffer);
		if (status != SUCCESS)
			return;
		status = try_pipe_or_logic_token(&current_cmd, &lex_current, buffer);
		if (status != SUCCESS)
			return;
	}
	check_final_parenthesis(&current_cmd, &lex_current, buffer);
}
//printf("token = %d, word = %s\n", lex_current->token_type, lex_current->word);
// print_lex(current_cmd->redirections_lst);
// print_lex(lex_current);