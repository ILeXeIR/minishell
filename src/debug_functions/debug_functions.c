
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
		dprintf(2, "]\tPRE_OPERATOR_TYPE=[");
		if (current_cmd->operator == AND_OPERATOR)
			dprintf(2, "AND");
		else if (current_cmd->operator == OR_OPERATOR)
			dprintf(2, "OR");
		else if (current_cmd->operator == PIPE)
			dprintf(2, "PIPE");
		else
			dprintf(2, "NONE");
		dprintf(2, "]\tLENGHT_OF_CMD_GROUP=[%d]", current_cmd->cmd_group_len);
		if (current_cmd->parenthesis_status == OPEN)
			dprintf(2, "\tPARENTHESIS_STATUS= OPEN");
		else if (current_cmd->parenthesis_status == CLOSED)
			dprintf(2, "\tPARENTHESIS_STATUS= CLOSED");
		else
			dprintf(2, "\tPARENTHESIS_STATUS= NONE");
		dprintf(2, "\tbuiltin=[%p]\n", current_cmd->builtin);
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
		else if (lex_current->token_type == AND_OPERATOR)
			dprintf(2, "<AND>");
		else if (lex_current->token_type == OR_OPERATOR)
			dprintf(2, "<OR>");
		else if (lex_current->token_type == PARENTHESIS_BEGIN)
			dprintf(2, "< ( >");
		else if (lex_current->token_type == PARENTHESIS_END)
			dprintf(2, "< ) >");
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

void check_cmd_position(t_command	**cmd_current, t_buffer *buffer)
{
	int j = 0;
	t_command *cmd_curry;

	// if (cmd_current == NULL)
	// {
	// 	printf("at position 0\t");
	// 	return ;
	// }
	// else if (*cmd_current == NULL)
	// {
	// 	printf("at position 0\t");
	// 	return ;
	// }
	cmd_curry = buffer->cmd_list;
	while (cmd_curry != *cmd_current && cmd_curry != NULL)
	{
		j++;
		cmd_curry = cmd_curry->next;
		// if (cmd_curry->arg_lst->word != NULL)
			// printf(" word: %s \n", cmd_curry->arg_lst->word);
	}
	// printf("at position %d\t", j);
}
