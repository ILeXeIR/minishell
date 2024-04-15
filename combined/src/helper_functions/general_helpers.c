/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   general_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/16 09:53:09 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/15 10:16:20 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"



void	error_message(int error_type, int type, t_lexer *lex)
{
	(void)error_type;
	char	*message;

	message = NULL;
	if (type == IN)
		message = ft_strdup("<");
	else if (type == OUT)
		message = ft_strdup(">");
	else if (type == HEREDOC)
		message = ft_strdup("<<");
	else if (type == AND_OPERATOR)
		message = ft_strdup("&&");
	else if (type == OR_OPERATOR)
		message = ft_strdup("||");
	else if (type == PIPE)
		message = ft_strdup("|");
	else if (type == APPEND)
		message = ft_strdup(">>");
	else if (type == NEW_LINE)
		message = ft_strdup("newline");
	else if (type == (t_token_type)SINGLE_QUOTE)
		message = ft_strdup("'");
	else if (type == (t_token_type)DOUBLE_QUOTE)
		message = ft_strdup("\"");
	else if (type == PARENTHESIS_BEGIN)
		message = ft_strdup("(");
	else if (type == PARENTHESIS_END)
		message = ft_strdup(")");
	else if (type == WORD)
		message = ft_strdup(lex->word);
	if (message != NULL)
	{
		printf("minishell: syntax error near '%s'\n", message);
		free(message);
	}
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
			break ;
		lex_node = lex_node->next;
		if (lex_node == NULL)
			break ;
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

void	free_lex_ptrs(t_buffer *buffer)
{
	t_lexer	**lex_ptrs;
	int		i;

	lex_ptrs = buffer->lex_ptrs;
	if (lex_ptrs == NULL)
		return ;
	i = 0;
	while (lex_ptrs[i] != NULL)
	{
		if (buffer->is_child == FALSE \
				&& lex_ptrs[i]->token_type == HEREDOC_RESOLVED)
			unlink(lex_ptrs[i]->word);
		if (lex_ptrs[i]->word != NULL)
			free(lex_ptrs[i]->word);
		free(lex_ptrs[i]);
		i++;
	}
	free(lex_ptrs);
	buffer->lex_ptrs = NULL;
}
