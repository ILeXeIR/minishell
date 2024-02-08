/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter.c                                     :+:         :+:    :+:  */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/15 12:43:33 by rverhoev          #+#    #+#             */
/*   Updated: 2023/10/15 12:43:34 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_lstiter(t_lexer *lst, void (*f)(void *))
{
	if (!f)
		return ;
	while (lst)
	{
		f(lst->word);
		lst = lst->next;
	}
}

//void function3(void *word)
//{
//	//char *str = malloc(sizeof(char) * 5);
//	//ft_strcpy(str, "test");
//	free(word);
//}
//int main()
//{
//	t_lexer *head;

//	head = ft_lstnew("head0");
//	head->next = ft_lstnew("head1");
//	head->next->next = ft_lstnew("head1");

//	printf("1 %s\n", (char *)head->word);
//	ft_lstiter(head, function1);
//	printf("1 %s\n", (char *)head->word);

//}