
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
		dprintf(2, "CMD:\targs=[");
		current_cmd_arg = current_cmd->arg_lst;
		while (current_cmd_arg != NULL)
		{
			dprintf(2, "{%s}", current_cmd_arg->word);
			current_cmd_arg = current_cmd_arg->next;
		}
		dprintf(2, "]");
		dprintf(2, "\tout lst=[");
		current_out = current_cmd->out_lst;
		while (current_out != NULL)
		{
			dprintf(2, "{%s", current_out->word);
			print_lex(current_out);
			dprintf(2, "}");
			current_out = current_out->next;
		}
		dprintf(2, "]");
		dprintf(2, "\tin lst=[");
		current_in = current_cmd->in_lst;
		while (current_in != NULL)
		{
			dprintf(2, "{%s", current_in->word);
			print_lex(current_in);
			dprintf(2, "}");
			current_in = current_in->next;
		}
		dprintf(2, "]\tbuiltin=[%p]\n", current_cmd->builtin);
		current_cmd = current_cmd->next;
	}
}

void	print_lex(t_lexer	*lex_lst)
{
	t_lexer	*lex_current;

	dprintf(2,"LEX:\t");
	lex_current = lex_lst;
	while (lex_current != NULL)
	{
		if (lex_current->token_type == PIPE)
			dprintf(2, "<PIPE>");
		else if (lex_current->token_type == IN)
			dprintf(2, "<IN>");
		else if (lex_current->token_type == OUT)
			dprintf(2, "<OUT>");
		else if (lex_current->token_type == HEREDOC)
			dprintf(2, "<HEREDOC>");
		else if (lex_current->token_type == APPEND)
			dprintf(2, "<APPEND>");
		else
			dprintf(2, "<%s>", lex_current->word);
		lex_current = lex_current->next;
	}
	dprintf(2,"\n");
}

void print_lex_ptrs(t_lexer **lex_arr)
{
	int i = 0;

	while (lex_arr[i])
	{
		dprintf(2, "%p->word %s\n", lex_arr[i], lex_arr[i]->word);
		i++;
	}
}
