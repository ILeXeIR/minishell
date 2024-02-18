/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/18 12:28:57 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/18 12:32:45 by rverhoev         ###   ########.fr       */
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
