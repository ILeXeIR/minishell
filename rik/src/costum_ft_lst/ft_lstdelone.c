/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                   :+:         :+:    :+:  */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/15 12:43:33 by rverhoev          #+#    #+#             */
/*   Updated: 2023/10/15 12:43:34 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_lstdelone(t_lexer *lst, void (*del)(void*))
{
	if (!lst || !del)
		return ;
	del(lst->word);
	free(lst);
	lst = 0;
}

//int main()
//{
//	t_lexer *head;

//	head = ft_lstnew("head0");
//	printf("%s\n", (char *)head->word);
//	ft_lstdelone(head, &delete);
//	//printf("%s\n", (char *)head->word);
//	//printf("%s\n", (char *)head->word);
//}