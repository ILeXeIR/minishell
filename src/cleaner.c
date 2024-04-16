/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   cleaner.c                                          :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/04/16 19:34:50 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/04/16 19:35:42 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_error(t_exit_code code, char *err_msg)
{
	ft_putstr_fd("minishell: ", 2);
	if (code == ERROR)
		ft_putstr_fd("too many arguments", 2);
	else if (err_msg != NULL)
		ft_putstr_fd(err_msg, 2);
	if (err_msg != NULL && errno != 0)
		ft_putstr_fd(": ", 2);
	if (errno != 0)
		ft_putstr_fd(strerror(errno), 2);
	ft_putstr_fd("\n", 2);
}

static void	free_cmd_list(t_buffer *buffer)
{
	t_command	*cmd;

	while (buffer->cmd_list != NULL)
	{
		cmd = buffer->cmd_list;
		buffer->cmd_list = cmd->next;
		free(cmd);
	}
}

void	clean_and_exit(t_exit_code code, t_buffer *buffer)
{
	if (code > 0)
		print_error(code, buffer->err_msg);
	if (code != NOT_EXIT)
		free_env_list(buffer);
	free_cmd_list(buffer);
	free_lex_ptrs(buffer);
	if (buffer->starting_cmd_of_group_ptr_array != NULL)
	{
		free(buffer->starting_cmd_of_group_ptr_array);
		buffer->starting_cmd_of_group_ptr_array = NULL;
	}
	buffer->lexer_list = NULL;
	if (buffer->std_in != -1 && code != NOT_EXIT)
		close(buffer->std_in);
	if (buffer->std_out != -1 && code != NOT_EXIT)
		close(buffer->std_out);
	if (buffer->pipefd_in > 0)
		close(buffer->pipefd_in);
	buffer->err_msg = NULL;
	if (code >= 0)
		exit(code);
	else if (code == EXIT_BUILTIN)
		exit(buffer->exit_status);
}
