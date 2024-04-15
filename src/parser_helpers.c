/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_helpers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 11:13:49 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/15 11:34:48 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

int	print_cmd_group_array(t_buffer *buffer)
{
	int i;

	t_command **array = buffer->starting_cmd_of_group_ptr_array;
	i = 0;
	printf("\n");
	while (array[i] != NULL)
	{
		printf("i = %d\topen?=%d\tpersonal_cnt%d\n", i, array[i]->parenthesis_status, array[i]->parenthesis_cnt_personal);
		i++;
	}
	printf("\n");
	return (0);
}

int	check_if_operator(t_lexer	**lex_current)
{
	if (*lex_current == NULL)
		return (FALSE);
	if ((*lex_current)->token_type == PIPE || (*lex_current)->token_type == AND_OPERATOR || (*lex_current)->token_type == OR_OPERATOR)
		return (TRUE);
	else
		return (FALSE);
}

int	check_parenthesis_after_word(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current) == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == PARENTHESIS_BEGIN)
	{
		return (SYNTAX_ERROR);
	}
	else
		return (NONE);
}

void	(*find_builtin(t_lexer *try_arg))()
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

int	move_in_out_nodes2(t_lexer	**redir_lst, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current)->next == NULL)
	{
		return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
	}
	else if ((*lex_current)->next->token_type != WORD)
	{
		return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type, *lex_current), SYNTAX_ERROR);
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