/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_helper_functions.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 12:20:06 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/10 14:14:04 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "helper_functions.h"

t_commands	*cmd_lstlast(t_commands *lst)
{
	t_commands	*current;

	if (lst == NULL)
		return (0);
	current = lst;
	while (current->next != NULL)
		current = current->next;
	return (current);
}

void	cmd_lstadd_back(t_commands **lst, t_commands *new)
{
	if (!lst || !new)
		return ;
	if (*lst == NULL)
		*lst = new;
	else
		cmd_lstlast(*lst)->next = new;
}

t_commands	*cmd_lstnew(char **args, int token)
{
	t_commands	*rtn;

	rtn = (t_commands *)malloc(sizeof(t_commands));
	if (!rtn)
		return (NULL);
	(*rtn).arguments = args;
	(*rtn).redirections_lst = NULL;
	(*rtn).next = NULL;
	return (rtn);
}
