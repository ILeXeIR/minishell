/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_parenthesis_logic.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 11:11:42 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/17 17:34:20 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

int	try_beginning_group(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	int	status;

	status = PARENTHESIS_BEGIN;
	while (status == PARENTHESIS_BEGIN)
	{
		status = try_parenthesis(current_cmd, lex_current, buffer);
		if (status == PARENTHESIS_END)
		{
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
		}
		else if (status == SYNTAX_ERROR)
			return (SYNTAX_ERROR);
	}
	return (SUCCESS);
}

int	try_ending_group(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	int	status;

	status = 0;
	while (status != NONE && status != EXIT)
	{
		status = try_parenthesis(current_cmd, lex_current, buffer);
		if (status == PARENTHESIS_BEGIN)
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
		else if (status == SYNTAX_ERROR)
			return (SYNTAX_ERROR);
	}
	return (status);
}

int	decrement_all_cmd_cnts(t_buffer *buffer)
{
	int i;
	int	decr_bool;


	// print_cmd_group_array(buffer);
	decr_bool = NONE_DECREMENTED;
	i = 0;
	while (buffer->starting_cmd_of_group_ptr_array[i] != NULL)
	{
		if (buffer->starting_cmd_of_group_ptr_array[i]->parenthesis_cnt_personal > 0)
		{
			buffer->starting_cmd_of_group_ptr_array[i]->parenthesis_cnt_personal--;
			decr_bool = DECREMENTED;
		}
		if (buffer->starting_cmd_of_group_ptr_array[i]->parenthesis_cnt_personal == 0)
			buffer->starting_cmd_of_group_ptr_array[i]->parenthesis_status = CLOSED;
		i++;
	}
	return (decr_bool);
}

void increment_all_open_groups_cnt(t_buffer *buffer)
{
	int i;

	i = 0;
	while (buffer->starting_cmd_of_group_ptr_array[i] != NULL)
	{
		if (buffer->starting_cmd_of_group_ptr_array[i]->parenthesis_status == OPEN)
		{
			buffer->starting_cmd_of_group_ptr_array[i]->parenthesis_cnt_personal += buffer->cmd_group_temporary_cnt;
		}
		i++;
	}
}

void	increase_lenght_previous_groups(t_buffer *buffer)
{
	int i;

	i = 0;
	while (buffer->starting_cmd_of_group_ptr_array[i] != NULL)
	{
		if (buffer->starting_cmd_of_group_ptr_array[i]->parenthesis_status == OPEN)
			buffer->starting_cmd_of_group_ptr_array[i]->cmd_group_len++;
		i++;
	}
}