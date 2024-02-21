/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   general_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/16 09:53:09 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/02/21 13:43:18 by rverhoev         ###   ########.fr       */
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

int	lex_size(t_lexer	*lex_node)
{
	int	i;

	i = 0;
	while (lex_node != NULL)
	{
		// printf("%p->word %s\n ", lex_node, lex_node->word);
		lex_node = lex_node->next;
		i++;
	}
	return (i);
}

void free_lex_ptrs(t_lexer **lex_ptrs)
{
	int	i;

	if (lex_ptrs == NULL)
		return;
	i = 0;
	while (lex_ptrs[i] != NULL)
	{
		if (lex_ptrs[i]->word != NULL)
			free(lex_ptrs[i]->word);
		free(lex_ptrs[i]);
		i++;
	}
	free(lex_ptrs);
	lex_ptrs = NULL;
}
