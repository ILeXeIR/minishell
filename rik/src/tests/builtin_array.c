/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_array.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/24 13:51:58 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/24 14:29:52 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void een(int test, int test2)
{
	printf("1 %d %d\n", test, test2);
	// return (0);
}

int	*twee()
{
	static int A;
	printf("2, so cool\n");
	// return (0);
	return (&A);
}

void drie()
{
	printf("3\n");
	// return (0);
}

void	(*find_builtin(char	*str))()
{
	void	*ptr_array[3][2] = {
		{"een", een},
		{"twee", (void *(*)())twee},
		{"drie", drie}
	};
	int	i;

	i = 0;
	while (i < 3)
	{
		if (ft_strcmp(ptr_array[i][0], str) == 0)
			return (ptr_array[i][1]);
		i++;
	}
	return (NULL);
}

int main(void)
{
	void	(*func)();
	int		*(*func2)();


	func = find_builtin("een");
	func2 = (int *(*)())find_builtin("twee");

	func(2, 3);
	printf("%p\n", func2());

}