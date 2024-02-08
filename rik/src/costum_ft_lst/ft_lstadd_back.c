/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                :+:         :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/15 12:43:33 by rverhoev          #+#    #+#             */
/*   Updated: 2023/10/15 12:43:34 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//geef t_lexer*  van eerste node(lst)
//vind laatse, next hiervan zet new erin
void	ft_lstadd_back(t_lexer **lst, t_lexer *new)
{
	if (!lst || !new)
		return ;
	if (*lst == NULL)
		*lst = new;
	else
		ft_lstlast(*lst)->next = new;
}

//int main()
//{
//	//t_lexer **listarray = malloc(sizeof(*t_lexer) * 4);
//	//listarray[]
//	t_lexer *lst;
//	lst = ft_lstnew("test1");
//	t_lexer *new = ft_lstnew("send to back of the line");
//	lst = ft_lstnew("head0");
//	(*lst).next = ft_lstnew("1");
//	(*lst).next->next = ft_lstnew("2");
//	(*lst).next->next->next = ft_lstnew("3");
//	(*lst).next->next->next->next = NULL;
//	printf("last %p\n", ft_lstlast(lst));
//	printf("new %p\n",new);
//	ft_lstadd_back(&lst, new);
//	printf("last %p\n", ft_lstlast(lst));
//	printf("new %p\n",new);
//	free(new->next);
//	free(new);
//}// memo leak