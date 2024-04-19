/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 13:26:29 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/18 21:18:09 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

extern int g_signal;

/**
 * $(adf)   ->   into command "adf"
 * something for lexer?
 *
 *
 *  $)adf     -> unexpected token
 * 	#
 * 	@
 *
 * 	${adf -> input prompt
 * 	/
 * 	$%adf ->  keep as is   $%adf
 * 	:
 * 	.
 * 	}
 *
 *  implement own logic also because mimicing bash is not necceracy
 */




/**
 * parses the last strpart and changes its str with expanded str if it finds a variable
 *
 * ~;
 * expands into home path
 *
 * $VAR;
 * expands to whatever content
 *
 * env expanded lex;
 * in the env expander eventually, when it expands into new lexes,
 * the first expanded part of env str is remained on last lex,
 * after a ' ' an new lex is made, the str of this is cut off of previous last lex.
 */
void try_expander(t_quotes_part **str_part_lst, t_buffer *buffer, char *line_point)
{
	t_quotes_part			*latest_part;
	t_insert_expand_tools	tools;

	init_index_tools(&tools);
	if (latest_part == NULL)
		return;
	latest_part = strpart_lstlast(*str_part_lst);
	if (latest_part->type == SINGLE_QUOTE)
		return;
	while (latest_part->part[tools.i] != '\0')
	{
		if (latest_part->part[tools.i] == '~' && tools.i == 0 && latest_part->type == NOQUOTES)
			expand_home(&tools, latest_part, str_part_lst, buffer);
		else if (latest_part->part[tools.i] == '$'
				&& check_char_after_dollar(latest_part->part[tools.i + 1]) == DO_EXPAND
				&& latest_part->part[tools.i + 1] != ' '
				&& if_dollar_is_last_and_no_following_strparts(&latest_part->part[tools.i] ,line_point) == FALSE)
			build_expanded_part(&tools, latest_part, str_part_lst, buffer);
		else
			tools.i++;
		latest_part = strpart_lstlast(*str_part_lst);
	}
}
// printf("string %s\n", &latest_part->part[tools.i]);
// printf("char %s\n", &latest_part->part[tools.i]);
// printf("%d i,  %s \n", tools.i, latest_part->part);