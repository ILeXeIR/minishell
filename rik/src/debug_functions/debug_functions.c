
#include "debug.h"

void	print_cmd_lst(t_command	*cmd_lst)
{
	t_command	*current_cmd;
	t_lexer		*current_cmd_arg;
	t_lexer		*current_out;
	t_lexer		*current_in;

	current_cmd = cmd_lst;
	while (current_cmd != NULL)
	{
		if (current_cmd == NULL)
			return ;
		printf("CMD:\targs=\t[");
		current_cmd_arg = current_cmd->cmd_arg;
		while (current_cmd_arg != NULL)
		{
			printf("%s ", current_cmd_arg->word);
			current_cmd_arg = current_cmd_arg->next;
		}
		printf("]");
		printf("\tout lst=\t[");
		current_out = current_cmd->out_lst;
		while (current_out != NULL)
		{
			printf("%s ", current_out->word);
			current_out = current_out->next;
		}
		printf("]");
		printf("\tin lst=\t[");
		current_in = current_cmd->in_lst;
		while (current_in != NULL)
		{
			printf("%s ", current_in->word);
			current_in = current_in->next;
		}
		printf("]");
		printf("\t%p, in = %p\n", current_cmd, current_cmd->in_lst);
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

void print_lex_ptrs(t_lexer **lex_arr)
{
	int i = 0;

	while (lex_arr[i])
	{
		printf("%p->word %s\n", lex_arr[i], lex_arr[i]->word);
		i++;
	}
}
