/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strpart_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/16 14:01:33 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/03/24 14:47:37 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_quotes_part	*strpart_lstnew(char *str, int quote_type, t_buffer *buffer)
{
	t_quotes_part	*rtn;

	rtn = (t_quotes_part *)malloc(sizeof(t_quotes_part));
	if (!rtn)
		clean_and_exit(MALLOC_ERROR, buffer);
	rtn->part = str;
	rtn->type = quote_type;
	rtn->next = NULL;
	return (rtn);
}

t_quotes_part	*strpart_lstlast(t_quotes_part *lst)
{
	t_quotes_part	*current;

	if (lst == NULL)
		return (0);
	current = lst;
	while (current->next != NULL)
		current = current->next;
	return (current);
}

void	strpart_lstadd_back(t_quotes_part **lst, t_quotes_part *new)
{
	if (!lst || !new)
		return ;
	if (*lst == NULL)
		*lst = new;
	else
		strpart_lstlast(*lst)->next = new;
}
