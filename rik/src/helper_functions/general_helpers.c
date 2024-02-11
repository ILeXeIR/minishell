

#include "helper_functions.h"

void	error_message(int error_type, char *word)
{
	printf("Minishell: syntax error near '%s'\n", word);
}

int	cmd_args_size(t_lexer	*lex_node)
{
	int	i;

	if (lex_node == NULL)
		return (0);
	i = 0;
	while (lex_node->token_type == WORD)
	{
		lex_node = lex_node->next;
		if (lex_node == NULL)
			break;
		i++;
	}
	return (i);
}
