/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 16:01:42 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/10 20:11:28 by rverhoev         ###   ########.fr       */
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

int		parenthethis_status;
int		starting_cmd_of_groups_index;


typedef enum e_parenthesis
{
	NO_PARE,
	FOUND_PARE,

} t_parenthesis;

static int	try_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current) == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == PARENTHESIS_BEGIN)
		parenthethis_status = PARENTHESIS_BEGIN;

	return (SUCCESS);
}

static int	check_final_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	// if not ok, syntax error
	return (SUCCESS);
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
		(*current_cmd)->next = cmd_lstnew(NULL, (*lex_current)->token_type);
		// (*current_cmd)->logic_type = (*lex_current)->token_type;
		(*current_cmd) = (*current_cmd)->next;
		(*lex_current) = (*lex_current)->next;
	}
	return (SUCCESS);
}

int	t_cmd_ptrs_len(t_command	**ptr_arr)
{
	int	i;

	i = 0;
	if (ptr_arr == NULL)
		return (i);
	while (ptr_arr[i] != NULL)
	{
		i++;
	}
	return (i);
}

/*
	returns when it reaches end of lex nodes or when syntax error occurs.

	buffer->exit_status is set whenever syntaxerror, (and func/malloc error?)


	&& ||
	minishell> command_1 || (command_2 | command_3 && (infile < command_4 || command_5 > out))
	
	no |, <, > before () or after

*/
void	parser(t_command **command_lst, t_lexer	**lex_lst, t_buffer *buffer)
{
	t_command	*current_cmd;
	t_lexer		*lex_current;
	int			status;
	t_command	**starting_cmd_of_group_ptr_array;

	starting_cmd_of_group_ptr_array = NULL;
	parenthethis_status = NO_PARE;
	starting_cmd_of_groups_index = -1;
	status = SUCCESS;
	status = try_parenthesis(&current_cmd, &lex_current, buffer);
	if (status != SUCCESS)
			return;
	*command_lst = cmd_lstnew(NULL, NONE);// NO_OPERATOR
	current_cmd = *command_lst;
	// check_pare_status_and_apply_func
	// after cmd_lstnew:
	if (parenthethis_status = PARENTHESIS_BEGIN)
	{
		t_command	**tmp_ptr_arr;
		int			len;

		len = t_cmd_ptrs_len(starting_cmd_of_group_ptr_array);
		tmp_ptr_arr = malloc(sizeof(t_command *) * (len + 1));
		tmp_ptr_arr[len] = NULL;
		if (len != 0)
			ft_memcpy((void *)tmp_ptr_arr, (void *)starting_cmd_of_group_ptr_array, len);
		if (len == 0)
			len++;
		starting_cmd_of_group_ptr_array = ft_realloc(starting_cmd_of_group_ptr_array, sizeof(t_command *) * (len + 1 + 1));
		starting_cmd_of_group_ptr_array[len + 1] = NULL;
		if (len != 0)
		{
			ft_memcpy((void *)tmp_ptr_arr, (void *)starting_cmd_of_group_ptr_array, len);
			starting_cmd_of_group_ptr_array[len + 1] = current_cmd;
		}
		else
			starting_cmd_of_group_ptr_array[len] = current_cmd;
		parenthethis_status = NO_PARE;
		starting_cmd_of_groups_index++;
	}

	//in try_pare
	if (parenthethis_status = PARENTHESIS_END)
	{
		starting_cmd_of_group_ptr_array[starting_cmd_of_groups_index].status = CLOSED;
		starting_cmd_of_groups_index--;
	}
	// check_pare_status_and_apply_func p2

	lex_current = *lex_lst;
	while (lex_current != NULL)
	{
		status = try_in_out_token(&current_cmd, &lex_current, buffer);
		if (status != SUCCESS)
			return;
		status = try_parenthesis(&current_cmd, &lex_current, buffer);
		/*
		if ("(")
		{
			// *
			// next cmd save 
			// static starting_cmd_i = -1;
			// ( =  -> starting_cmd_i++;, + cmd[starting_cmd_i = 0] (open)
			// + "|"
			// + cmd , cmd[0].lenght++
			// + "&&" 
			// ( =  -> starting_cmd_i++; + cmd[1] (open), so its also + cmd -> cmd[previous(0)].lenght++
			// + "|"
			// + cmd , cmd[previous (0 and 1)].lenght++;
			// ) =  -> cmd[1] (close), starting_cmd_i--;
			// ) =  -> cmd[0] (close), starting_cmd_i--;
			// static starting_cmd_i == -1;
		}
		*/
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