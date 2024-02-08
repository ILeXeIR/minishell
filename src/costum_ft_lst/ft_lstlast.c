/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast.c                                     :+:         :+:    :+:  */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/15 12:43:33 by rverhoev          #+#    #+#             */
/*   Updated: 2023/10/15 12:43:34 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_lexer	*ft_lstlast(t_lexer *lst)
{
	t_lexer	*current;

	if (lst == NULL)
		return (0);
	current = lst;
	while (current->next != NULL)
		current = current->next;
	return (current);
}
//int main()
//{
//	t_lexer *head;
//	t_lexer *last;
//	int i;
//	int size;
//	i = 1;
//	head = ft_lstnew("head0");
//	(*head).next = ft_lstnew("1");
//	(*head).next->next = ft_lstnew("2");
//	(*head).next->next->next = ft_lstnew("3");
//	(*head).next->next->next->next = NULL;
//	//printf("%s", (char *)(*head).next->next->next->word);
//	last = ft_lstlast(head);
//	//printf("%s", (char *)last->word);
//	//free(ft_lstlast(head));
//}//memo leaaak