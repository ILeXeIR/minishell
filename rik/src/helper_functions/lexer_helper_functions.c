/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_helper_functions.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/10 12:15:34 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/10 13:26:49 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_lexer	*lex_lstlast(t_lexer *lst)
{
	t_lexer	*current;

	if (lst == NULL)
		return (0);
	current = lst;
	while (current->next != NULL)
		current = current->next;
	return (current);
}

void	lex_lstadd_back(t_lexer **lst, t_lexer *new)
{
	if (!lst || !new)
		return ;
	if (*lst == NULL)
		*lst = new;
	else
		lex_lstlast(*lst)->next = new;
}

t_lexer	*lex_lstnew(char *word, int token)
{
	t_lexer	*rtn;

	rtn = (t_lexer *)malloc(sizeof(t_lexer));
	if (!rtn)
		return (NULL);
	(*rtn).word = word;
	(*rtn).token_type = token;
	(*rtn).next = NULL;
	return (rtn);
}