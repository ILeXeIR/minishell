/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   general_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/16 09:53:09 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/02/16 14:42:29 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "helper_functions.h"

void	error_message(int error_type, char *word)
{
	(void)error_type;
	printf("Minishell: syntax error near '%s'\n", word);
}

int	cmd_lex_size(t_lexer	*lex_node)
{
	int	i;

	if (lex_node == NULL)
		return (0);
	i = 0;
	while (lex_node != NULL)
	{
		if (lex_node->token_type == PIPE)
			break;
		lex_node = lex_node->next;
		if (lex_node == NULL)
			break;
		i++;
	}
	return (i);
}
