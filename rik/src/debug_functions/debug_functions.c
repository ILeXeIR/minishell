
#include "debug.h"

void	print_cmd_lst(t_commands	*cmd_lst)
{
	t_commands	*current_cmd;
	t_lexer		*current_redir;
	int			i;

	current_cmd = cmd_lst;
	while (current_cmd != NULL)
	{
		if (current_cmd == NULL)
			return ;
		if (current_cmd->arguments == NULL)
			return ;
		i = 0;
		printf("CMD:\targs=\t[", current_cmd->arguments);
		while (current_cmd->arguments[i] != NULL)
		{
			printf("%s ", current_cmd->arguments[i]);
			i++;
		}
		printf("%s]", current_cmd->arguments[i]);
		if (current_cmd->redirections_lst == NULL)
		{
			printf("\n");
			current_cmd = current_cmd->next;
			continue;
		}
		printf("\tredir=\t[");
		current_redir = current_cmd->redirections_lst;
		while (current_redir != NULL)
		{
			printf("%s ", current_redir->word);
			current_redir = current_redir->next;
		}
		printf("]");
		printf("\t%p, redirlst = %p\n", current_cmd, current_cmd->redirections_lst);
		current_cmd = current_cmd->next;
	}
}

void	print_lex(t_lexer	*lex_lst)
{
	t_lexer	*lex_current;

	lex_current = lex_lst;
	while (lex_current != NULL)
	{
		if (lex_current->token_type == PIPE)
			printf("<PIPE>");
		else if (lex_current->token_type == IN)
			printf("<IN>");
		else if (lex_current->token_type == OUT)
			printf("<OUT>");
		else if (lex_current->token_type == HEREDOC)
			printf("<HEREDOC>");
		else if (lex_current->token_type == APPEND)
			printf("<APPEND>");
		else
			printf("<%s>", lex_current->word);
		lex_current = lex_current->next;
	}
	printf("\n");
}
