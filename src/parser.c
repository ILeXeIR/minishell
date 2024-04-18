/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 16:01:42 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/18 12:46:29 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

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
		status = move_in_out_nodes2(&(*current_cmd)->in_lst, lex_current, buffer);
	else if ((*lex_current)->token_type == OUT || (*lex_current)->token_type == APPEND)
	{
		status = move_in_out_nodes2(&(*current_cmd)->out_lst, lex_current, buffer);
		if (status != SUCCESS)
			return (status);
		status = try_ending_group(current_cmd, lex_current, buffer);
		if (status == PARENTHESIS_END && check_if_operator(&(*lex_current)->next) == TRUE)
			status = try_pipe_or_logic_token(current_cmd, lex_current, buffer);
	}
	return (status);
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
			if (check_parenthesis_after_word(current_cmd, &(*lex_current)->next, buffer) == SYNTAX_ERROR)
				return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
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

/**
 * when a operator is found; &&, || or |. then a new cmd is made
 * try_parenthesis doesnt do this
 * 
 * sets
 * 
 * closes pare status if neccecary
 * 
*/
int	try_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current) == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == PARENTHESIS_BEGIN)
	{
		buffer->cmd_group_logic_status = PARENTHESIS_BEGIN;
		buffer->cmd_group_temporary_cnt++;
		if ((*lex_current)->next == NULL)
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
		(*lex_current) = (*lex_current)->next;
		return (PARENTHESIS_BEGIN);
	}
	else if ((*lex_current)->token_type == PARENTHESIS_END)
	{
		// printf("cnt %d - 1\n", buffer->cmd_group_temporary_cnt);
		// printf("hello %d  \n", (*lex_current)->token_type);
		if (buffer->starting_cmd_of_groups_index == -1)
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
		// printf("test1\n");
		if (decrement_all_cmd_cnts(buffer) == NONE_DECREMENTED)
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
		// printf("test2\n");
		buffer->cmd_group_logic_status = PARENTHESIS_END;
		(*lex_current) = (*lex_current)->next;
		return (PARENTHESIS_END);
	}
	else
		return (NONE);
}

/**
 * checks current token to see if it is either a PIPE or one of the 2 logic tokens; AND, OR
 * checks syntax error
 * sets 'logic type' of current command
 * builds new cmd
*/
int	try_pipe_or_logic_token(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current) == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == PIPE || (*lex_current)->token_type == AND_OPERATOR || (*lex_current)->token_type == OR_OPERATOR)
	{
		if ((*lex_current)->next == NULL)
		{
			return (buffer->exit_status = SYNTAX_ERROR, check_cmd_position(current_cmd, buffer), error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
		}
		else if ((*current_cmd)->arg_lst == NULL || ((*lex_current)->next->token_type != WORD && (*lex_current)->next->token_type != PARENTHESIS_BEGIN))
		{
			return (buffer->exit_status = SYNTAX_ERROR, check_cmd_position(current_cmd, buffer), error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
		}
		(*current_cmd)->next = cmd_lstnew(NULL, (*lex_current)->token_type, buffer);
		(*current_cmd) = (*current_cmd)->next;
		(*lex_current) = (*lex_current)->next;
		if (try_beginning_group(current_cmd, lex_current, buffer) == SYNTAX_ERROR)
			return (SYNTAX_ERROR);
		increment_all_open_groups_cnt(buffer);
		(*current_cmd)->parenthesis_cnt_personal = buffer->cmd_group_temporary_cnt;
		buffer->cmd_group_temporary_cnt = 0;
		increase_lenght_previous_groups(buffer);
		try_add_cmd_to_ptr_array(*current_cmd, buffer);
	}
	return (SUCCESS);
}

/*
	returns when it reaches end of lex nodes or when syntax error occurs.
	buffer->exit_status is set whenever syntaxerror, (and func/malloc error?)

	&& ||
	minishell> command_1 || (command_2 | command_3 && (infile < command_4 || command_5 > out))
	
	no |, <, > before () or after
	(echo aaaa || echo test && eco 3) || ((echo test && echo twee ) 			|| echo drie && (echo vier || echo 5 > out))

	echo			tabstest		
	een			twee		drie				

	at beginning parenthesis token, tmp_parentethis is incremented, the group_logic_cnt of each 'open' group is incremented,
	this is personal for each group and the new group, which is assigned to the beginning cmd.

	at the end all counters must be zero (equal amount of '('  and ')'). So all are closed.

*/
void	parser(t_command **command_lst, t_lexer	**lex_lst, t_buffer *buffer)
{
	t_command	*current_cmd;
	t_lexer		*lex_current;

	lex_current = *lex_lst;
	init_cmd_group_logic(buffer);
	*command_lst = cmd_lstnew(NULL, NONE, buffer);
	current_cmd = *command_lst;
	if (try_beginning_group(&current_cmd, &lex_current, buffer) == SYNTAX_ERROR)
		return ;
	current_cmd->parenthesis_cnt_personal = buffer->cmd_group_temporary_cnt;
	if (buffer->cmd_group_logic_status == PARENTHESIS_BEGIN)
		try_add_cmd_to_ptr_array(current_cmd, buffer);
	while (lex_current != NULL)
	{
		if (try_in_out_token(&current_cmd, &lex_current, buffer) == SYNTAX_ERROR)
			return ;
		if (try_parenthesis(&current_cmd, &lex_current, buffer) == SYNTAX_ERROR)
			return ;
		if (try_word_token(&current_cmd, &lex_current, buffer) == SYNTAX_ERROR)
			return ;
		if (try_pipe_or_logic_token(&current_cmd, &lex_current, buffer) > SUCCESS)
			return ;
	}
	check_group_cnts(buffer, &lex_current);
}
//printf("token = %d, word = %s\n", lex_current->token_type, lex_current->word);
// print_lex(current_cmd->redirections_lst);
// print_lex(lex_current);