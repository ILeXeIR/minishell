/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/22 21:21:46 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/25 19:23:04 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "debug.h"

void	print_cmd_lst(t_cmd *cmd_lst)
{
	t_cmd		*cmd_cur;
	t_lexer		*cmd_cur_arg;
	t_lexer		*current_out;
	t_lexer		*current_in;

	cmd_cur = cmd_lst;
	while (cmd_cur != NULL)
	{
		if (cmd_cur == NULL)
			return ;
		dprintf(2, "CMD:\targs=[");
		cmd_cur_arg = cmd_cur->arg_lst;
		while (cmd_cur_arg != NULL)
		{
			dprintf(2, "{%s}", cmd_cur_arg->word);
			cmd_cur_arg = cmd_cur_arg->next;
		}
		dprintf(2, "]");
		dprintf(2, "\tout lst=[");
		current_out = cmd_cur->out_lst;
		while (current_out != NULL)
		{
			dprintf(2, "{%s", current_out->word);
			print_lex(current_out);
			dprintf(2, "}");
			current_out = current_out->next;
		}
		dprintf(2, "]");
		dprintf(2, "\tin lst=[");
		current_in = cmd_cur->in_lst;
		while (current_in != NULL)
		{
			dprintf(2, "{%s", current_in->word);
			print_lex(current_in);
			dprintf(2, "}");
			current_in = current_in->next;
		}
		dprintf(2, "]\tPRE_OPERATOR_TYPE=[");
		if (cmd_cur->operator == AND_OPERATOR)
			dprintf(2, "AND");
		else if (cmd_cur->operator == OR_OPERATOR)
			dprintf(2, "OR");
		else if (cmd_cur->operator == PIPE)
			dprintf(2, "PIPE");
		else
			dprintf(2, "NONE");
		dprintf(2, "]\tLENGHT_OF_CMD_GROUP=[%d]", cmd_cur->cmd_group_len);
		if (cmd_cur->parenthesis_status == OPEN)
			dprintf(2, "\tPARENTHESIS_STATUS= OPEN");
		else if (cmd_cur->parenthesis_status == CLOSED)
			dprintf(2, "\tPARENTHESIS_STATUS= CLOSED");
		else
			dprintf(2, "\tPARENTHESIS_STATUS= NONE");
		dprintf(2, "\tbuiltin=[%p]\n", cmd_cur->builtin);
		cmd_cur = cmd_cur->next;
	}
}

void	print_strparts(t_quotes_part *cur_strpart)
{
	printf("_____________\n");

	while (cur_strpart != NULL)
	{
		printf("part:%s\t", cur_strpart->part);
		cur_strpart = cur_strpart->next;
	}
	printf("\n_____________\n");
}

void	print_lex(t_lexer *lex_lst)
{
	t_lexer	*lex_cur;

	dprintf(2, "LEX:\t");
	lex_cur = lex_lst;
	while (lex_cur != NULL)
	{
		if (lex_cur->token_type == PIPE)
			dprintf(2, "<PIPE>");
		else if (lex_cur->token_type == IN)
			dprintf(2, "<IN>");
		else if (lex_cur->token_type == OUT)
			dprintf(2, "<OUT>");
		else if (lex_cur->token_type == HEREDOC)
			dprintf(2, "<HEREDOC>");
		else if (lex_cur->token_type == AND_OPERATOR)
			dprintf(2, "<AND>");
		else if (lex_cur->token_type == OR_OPERATOR)
			dprintf(2, "<OR>");
		else if (lex_cur->token_type == PARENTHESIS_BEGIN)
			dprintf(2, "< ( >");
		else if (lex_cur->token_type == PARENTHESIS_END)
			dprintf(2, "< ) >");
		else if (lex_cur->token_type == APPEND)
			dprintf(2, "<APPEND>");
		else
			dprintf(2, "<%s>", lex_cur->word);
		lex_cur = lex_cur->next;
	}
	dprintf(2, "\n");
}

void	print_lex_ptrs(t_lexer **lex_arr)
{
	int	i;

	i = 0;
	while (lex_arr[i])
	{
		dprintf(2, "%p->word %s\n", lex_arr[i], lex_arr[i]->word);
		i++;
	}
}

void	check_cmd_position(t_cmd **cmd_current, t_buffer *buffer)
{
	int		j;
	t_cmd	*cmd_curry;

	j = 0;
	cmd_curry = buffer->cmd_list;
	while (cmd_curry != *cmd_current && cmd_curry != NULL)
	{
		j++;
		cmd_curry = cmd_curry->next;
	}
}
