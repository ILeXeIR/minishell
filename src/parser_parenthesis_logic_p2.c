/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_parenthesis_logic_p2.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 11:15:59 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/15 11:28:17 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"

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
		buffer->cmd_group_temporary_cnt = 0;
	}
}

int	check_group_cnts(t_buffer *buffer, t_lexer **lex_current)
{
	int i;

	i = 0;
	while (buffer->starting_cmd_of_group_ptr_array[i] != NULL)
	{
		if (buffer->starting_cmd_of_group_ptr_array[i]->parenthesis_status == OPEN)
		{
			return (buffer->exit_status = SYNTAX_ERROR, error_message(SYNTAX_ERROR, NEW_LINE, *lex_current), SYNTAX_ERROR);
		}
		i++;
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
	buffer->cmd_group_temporary_cnt = 0;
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