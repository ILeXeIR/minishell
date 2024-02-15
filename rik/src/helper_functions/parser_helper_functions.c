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

	(void)args;
	rtn = (t_commands *)malloc(sizeof(t_commands));
	if (!rtn)
		return (NULL);
	(*rtn).arguments = NULL;
	(*rtn).redirections_lst = NULL;
	(*rtn).next = NULL;
	return (rtn);
}

/*
	put lex_node in new redir variable,
	set old lex variable to lex_node->next.
	redir variable's node->next to NULL.
	handling as seperate lists, otherwise it also has all next links.
*/
void	lexnode_to_redir_lst(t_lexer	**redir_cur, t_lexer	**lex_current)
{
	t_lexer	*tmp;

	if (*redir_cur == NULL)
	{
		tmp = *lex_current;
		(*lex_current) = (*lex_current)->next;
		tmp->next = NULL;
		*redir_cur = tmp;
	}
	else
	{
		tmp = *lex_current;
		(*lex_current) = (*lex_current)->next;
		tmp->next = NULL;
		lex_lstlast(*redir_cur)->next = tmp;
	}
}