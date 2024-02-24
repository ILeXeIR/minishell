/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/18 12:28:57 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/24 13:39:37 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "helper_functions.h"

void	free_cmd_lst(t_command *command_lst)
{
	int 		i;
	t_command	*tmp;

	i = 0;
	while (command_lst != NULL)
	{
		tmp = command_lst;
		command_lst = command_lst->next;
		free(tmp);
		tmp = NULL;
	}
}
void	free_all(t_buffer	*buffer, char	*line)
{
		free_cmd_lst(buffer->cmd_list);
		free_lex_ptrs(buffer->lex_ptrs);
		free(line);
		buffer->cmd_list = NULL;
		buffer->lexer_list = NULL;
		line = NULL;
}

void	clear_part_lst(t_quotes_part *str_part_lst)
{
	t_quotes_part *tmp;

	while (str_part_lst != NULL)
	{
		tmp = str_part_lst->next;
		if (str_part_lst->part != NULL)
			free(str_part_lst->part);
		free(str_part_lst);
		str_part_lst = tmp;
	}
}

void	print_error(int code, char *err_msg)
{
	if (code == 1)
		ft_putstr_fd("minishell: too many arguments", 2);
	if (err_msg != NULL)
		ft_putstr_fd(err_msg, 2);
	ft_putstr_fd("\n", 2);
}

void	free_array(char **array)
{
	int	i;

	if (array == NULL)
		return ;
	i = 0;
	while (array[i] != NULL)
		free(array[i++]);
	free(array);
}

void	clean_and_exit(t_exit_code code, t_buffer *buffer)
{
	if (code > 0)
		print_error(code, buffer->err_msg);
	// free_lexer_list(buffer);
	// free_cmd_list(buffer);
	// printf("freeing %d\n", (int)code);
	if (code != 0)
	{
		free_cmd_lst(buffer->cmd_list);
		free_lex_ptrs(buffer->lex_ptrs);
		buffer->cmd_list = NULL;
		buffer->lexer_list = NULL;
	}
	if (buffer->err_msg != NULL)
		free(buffer->err_msg);
	if (code >= 0)
	{
		free_env_list(buffer);
		exit(code);
	}
}