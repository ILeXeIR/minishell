/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 16:01:42 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/12 19:44:03 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	try_add_cmd_to_ptr_array(t_command	*current_cmd, t_buffer *buffer);
static int	try_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer);
static int	try_pipe_or_logic_token(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer);

static int	move_in_out_nodes2(t_lexer	**redir_lst, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current)->next == NULL)
	{
		return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, NEW_LINE), SYNTAX_ERROR);
	}
	else if ((*lex_current)->next->token_type != WORD)
	{
		return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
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
		status = move_in_out_nodes2(&(*current_cmd)->in_lst, lex_current, buffer);
	else if ((*lex_current)->token_type == OUT || (*lex_current)->token_type == APPEND)
	{
		status = move_in_out_nodes2(&(*current_cmd)->out_lst, lex_current, buffer);
		int	status2;

		status2 = PARENTHESIS_END;
		while (status2 == PARENTHESIS_END)
		{
			status2 = try_parenthesis(current_cmd, lex_current, buffer);
			if (status2 == PARENTHESIS_BEGIN)
				return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
			else if (status2 == SYNTAX_ERROR)
				return (SYNTAX_ERROR);
		}
		status = try_pipe_or_logic_token(current_cmd, lex_current, buffer);
	}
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
	int			status;

	status = SUCCESS;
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
		// int	status2;

		// status2 = PARENTHESIS_END;
		// while (status2 == PARENTHESIS_END)
		// {
		// 	status2 = try_parenthesis(current_cmd, lex_current, buffer);
		// 	if (status2 == PARENTHESIS_BEGIN)
		// 		return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
		// 	else if (status2 == SYNTAX_ERROR)
		// 		return (SYNTAX_ERROR);
		// }
		// status = try_pipe_or_logic_token(current_cmd, lex_current, buffer);
	}
	return (status);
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
static int	try_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	if ((*lex_current) == NULL)
		return (EXIT);
	if ((*lex_current)->token_type == PARENTHESIS_BEGIN)
	{
		buffer->cmd_group_logic_status = PARENTHESIS_BEGIN;
		buffer->cmd_group_begin_cnt++;
		(*lex_current) = (*lex_current)->next;
		return (PARENTHESIS_BEGIN);
	}
	else if ((*lex_current)->token_type == PARENTHESIS_END)
	{
		printf("cnt %d - 1\n", buffer->cmd_group_begin_cnt);
		printf("index %d\n", buffer->starting_cmd_of_groups_index);
		if (buffer->starting_cmd_of_groups_index == -1 || buffer->cmd_group_begin_cnt == 0)
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
		buffer->cmd_group_logic_status = PARENTHESIS_END;
		(*lex_current) = (*lex_current)->next;
		buffer->starting_cmd_of_group_ptr_array[buffer->starting_cmd_of_groups_index]->parenthesis_status = CLOSED;
		buffer->cmd_group_begin_cnt--;
		buffer->starting_cmd_of_groups_index--;
		return (PARENTHESIS_END);
	}
	else
		return (NONE);
}
//buffer->cmd_group_logic_status = NONE, 
static int	check_final_parenthesis(t_command	**current_cmd, t_lexer	**lex_current, t_buffer *buffer)
{
	if (buffer->starting_cmd_of_groups_index != -1 || buffer->cmd_group_begin_cnt > 1)
		return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, NEW_LINE), SYNTAX_ERROR);
	return (SUCCESS);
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
	if ((*lex_current)->token_type == PIPE || (*lex_current)->token_type == AND_OPERATOR || (*lex_current)->token_type == OR_OPERATOR)
	{
		if ((*lex_current)->next == NULL)
		{
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, NEW_LINE), SYNTAX_ERROR);
		}
		else if ((*current_cmd)->arg_lst == NULL || ((*lex_current)->next->token_type != WORD && (*lex_current)->next->token_type != PARENTHESIS_BEGIN))
		{
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
		}
		(*current_cmd)->next = cmd_lstnew(NULL, (*lex_current)->token_type);
		// (*current_cmd)->logic_type = (*lex_current)->token_type;
		(*current_cmd) = (*current_cmd)->next;
		(*lex_current) = (*lex_current)->next;
		int	status;

		status = PARENTHESIS_BEGIN;
		while (status == PARENTHESIS_BEGIN)
		{
			status = try_parenthesis(current_cmd, lex_current, buffer);
			if (status == PARENTHESIS_END)
				return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
			else if (status == SYNTAX_ERROR)
				return (SYNTAX_ERROR);
		}
		// if (buffer->cmd_group_logic_status == PARENTHESIS_BEGIN)
		increase_lenght_previous_groups(buffer);
		try_add_cmd_to_ptr_array(*current_cmd, buffer);
		// else if (buffer->cmd_group_logic_status == PARENTHESIS_END)
		// 	return (error_message(SYNTAX_ERROR, (*lex_current)->token_type), SYNTAX_ERROR);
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

void	init_cmd_group_logic(t_buffer *buffer)
{
	buffer->starting_cmd_of_group_ptr_array = malloc(sizeof(t_command *));
	if (!buffer->starting_cmd_of_group_ptr_array)
		clean_and_exit(MALLOC_ERROR, buffer);
	buffer->starting_cmd_of_group_ptr_array[0] = NULL;
	buffer->cmd_group_logic_status = NONE;
	buffer->starting_cmd_of_groups_index = -1;
	buffer->cmd_group_begin_cnt = 0;
}

void	init_cmd_array(int	len, t_buffer *buffer)
{
	int i;

	i = 0;
	while (i <= len + SPACE_FOR_NEW_CMD)
	{
		buffer->starting_cmd_of_group_ptr_array[i] = NULL;
		i++;
	}
}

/**
 * 
 * copies old data into temp array
 * 
 * realloc the cmd array with space for one extra
 * copy temp array back and add new cmd.
*/
void	update_cmd_array(t_buffer *buffer, t_command	*current_cmd)
{
	t_command	**tmp_ptr_arr;
	int			len;

	len = t_cmd_ptrs_len(buffer->starting_cmd_of_group_ptr_array);
	tmp_ptr_arr = malloc(sizeof(t_command *) * (len + SPACE_FOR_NULL_TERM));
	if (!tmp_ptr_arr)
		clean_and_exit(MALLOC_ERROR, buffer);
	if (len != 0)
		ft_memcpy((void *)tmp_ptr_arr, (void *)buffer->starting_cmd_of_group_ptr_array, sizeof(t_command *) * len);
	buffer->starting_cmd_of_group_ptr_array = ft_realloc((void *)buffer->starting_cmd_of_group_ptr_array, sizeof(t_command *) * (len + SPACE_FOR_NEW_CMD + SPACE_FOR_NULL_TERM));
	if (!buffer->starting_cmd_of_group_ptr_array)
		clean_and_exit(MALLOC_ERROR, buffer);
	buffer->starting_cmd_of_group_ptr_array[buffer->starting_cmd_of_groups_index + SPACE_FOR_NULL_TERM] = NULL;
	if (len != 0)
	{
		init_cmd_array(len, buffer);
		ft_memcpy((void *)buffer->starting_cmd_of_group_ptr_array, (void *)tmp_ptr_arr, sizeof(t_command *) * len);
		buffer->starting_cmd_of_group_ptr_array[len + SPACE_FOR_NEW_CMD] = NULL;
	}
	free(tmp_ptr_arr);
	buffer->starting_cmd_of_group_ptr_array[buffer->starting_cmd_of_groups_index] = current_cmd;
}

/**
 * after a new cmd arises,
 * check if logic status says there is a beginning parenthesis
 * 
 * 
*/
void	try_add_cmd_to_ptr_array(t_command	*current_cmd, t_buffer *buffer)
{
	// check_pare_status_and_apply_func
	// after cmd_lstnew:
	if (buffer->cmd_group_logic_status == PARENTHESIS_BEGIN)
	{
		buffer->starting_cmd_of_groups_index++;
		update_cmd_array(buffer, current_cmd);
		// printf("helloindexgroup %d\n", buffer->starting_cmd_of_groups_index);
		buffer->starting_cmd_of_group_ptr_array[buffer->starting_cmd_of_groups_index]->parenthesis_status = OPEN;
		buffer->cmd_group_logic_status = NONE;
	}
}
// while (i < len + SPACE_FOR_NEW_CMD)
// {
// 	printf("%p\n", buffer->starting_cmd_of_group_ptr_array[i]);
// 	i++;
// }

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

	lex_current = *lex_lst;
	init_cmd_group_logic(buffer);
	*command_lst = cmd_lstnew(NULL, NONE);
	current_cmd = *command_lst;
	if (try_parenthesis(&current_cmd, &lex_current, buffer) == SYNTAX_ERROR)
		return;
	if (buffer->cmd_group_logic_status == PARENTHESIS_BEGIN)
		try_add_cmd_to_ptr_array(current_cmd, buffer);
	while (lex_current != NULL)
	{
		if (try_in_out_token(&current_cmd, &lex_current, buffer) == SYNTAX_ERROR)
			return;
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
		if (try_parenthesis(&current_cmd, &lex_current, buffer) == SYNTAX_ERROR)
			return;
		if (try_word_token(&current_cmd, &lex_current, buffer) == SYNTAX_ERROR)
			return;
		if (try_pipe_or_logic_token(&current_cmd, &lex_current, buffer) > SUCCESS)
			return;
	}
	check_final_parenthesis(&current_cmd, &lex_current, buffer);
}
//printf("token = %d, word = %s\n", lex_current->token_type, lex_current->word);
// print_lex(current_cmd->redirections_lst);
// print_lex(lex_current);