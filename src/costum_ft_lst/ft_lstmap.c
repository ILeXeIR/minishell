/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                      :+:         :+:    :+:  */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/15 12:43:33 by rverhoev          #+#    #+#             */
/*   Updated: 2023/10/15 12:43:34 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//cc ft_lstmap.c ft_lstnew.c ft_delete.c 
//ft_strcpy.c ft_lstclear.c ft_lstdelone.c 
//ft_lstadd_back.c ft_memcpy.c ft_lstlast.c ft_strlen.c
//static void	*hmmmmm(t_lexer *lst, t_lexer *lst2, void (*del)(void *))
//{
//}

t_lexer	*ft_lstmap(t_lexer *lst, void *(*f)(void *), void (*del)(void *))
{
	t_lexer	*new_list;
	t_lexer	*new_node;
	void	*made_word;

	if (!f || !lst || !del)
		return (NULL);
	new_list = NULL;
	while (lst)
	{
		made_word = f(lst->word);
		new_node = ft_lstnew(made_word);
		if (!new_node)
		{
			del(made_word);
			ft_lstclear(&new_list, (*del));
			return (new_list);
		}
		ft_lstadd_back(&new_list, new_node);
		lst = lst->next;
	}
	return (new_list);
}
//printf("word old %ld", (long int)lst->word);
//lst->word = made_word;
//printf("word new %ld", (long int)new_list->word);
//t_lexer	*ft_lstmap(t_lexer *lst, void *(*f)(void *), void (*del)(void *))
//{
//	t_lexer	*new_list;
//	t_lexer	*new_node;
//	void	*set;

//	if (!lst || !f || !del)
//		return (NULL);
//	new_list = NULL;
//	while (lst)
//	{
//		set = f(lst->word);
//		new_node = ft_lstnew(set);
//		if (!new_node)
//		{
//			del(set);
//			ft_lstclear(&new_list, (*del));
//			return (new_list);
//		}
//		ft_lstadd_back(&new_list, new_node);
//		lst = lst->next;
//	}
//	return (new_list);
//}
//printf("1 %s\n", (char *)lst->word);
//static void *function1(void *word)
//{
//	char str[] = "test\0";
//	word = (char *)malloc(sizeof(char) * ft_strlen(str) + 1);
//	ft_memcpy(word, str, 6);
//	return (word);
//}
//int main()
//{
//	t_lexer *head;
//	t_lexer *lsthead2;
//	head = ft_lstnew("head0");
//	head->next = ft_lstnew("head1");
//	head->next->next = ft_lstnew("head1");
//	head->next->next->next = NULL;
//	printf("before %s\n", (char *)head->word);
//	lsthead2 = ft_lstmap(head, &function1, hmmmmm);
//	printf("after %s\n", (char *)lsthead2->word);
////	ft_lstclear(&lsthead2, ft_delete);
////	ft_lstclear(&head, ft_delete);
//}