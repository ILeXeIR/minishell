/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   executor.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/16 16:21:13 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/16 20:03:40 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	executor(t_buffer *buffer)
{
	t_command	*command;
	int			std_in_out[2];

	command = buffer->cmd_list;
	std_in_out[0] = dup(STDIN_FILENO);
	std_in_out[1] = dup(STDOUT_FILENO);
	if (std_in_out[0] == -1 || std_in_out[1] == 1)
		clean_and_exit(FUNC_ERROR, buffer);
	while (command != NULL)
	{
		// set_input(command->in_lst, buffer);
		// set_output(command->out_lst, buffer);
		// exec_command(command->arg_lst, buffer);
		command = command->next;
	}
	if (dup2(std_in_out[0], STDIN_FILENO) == -1 || \
			dup2(std_in_out[1], STDOUT_FILENO) == -1)
		clean_and_exit(FUNC_ERROR, buffer);
	close(std_in_out[0]);
	close(std_in_out[1]);
}
