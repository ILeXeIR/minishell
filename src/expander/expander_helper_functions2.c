/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   expander_helper_functions2.c                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: rikverhoeven <rikverhoeven@student.42.f      +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/04/19 12:44:43 by rikverhoeve   #+#    #+#                 */
/*   Updated: 2024/04/23 19:07:34 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

int	check_if_strpart_will_expand(t_quotes_part *str_part_lst, char *line_point)
{
	t_quotes_part			*latest_part;
	t_insert_expand_tools	tools;

	tools.i = 0;
	latest_part = strpart_lstlast(str_part_lst);
	if (latest_part->type == SINGLE_QUOTE)
		return (FALSE);
	while (latest_part->part[tools.i] != '\0')
	{
		if (env_expand_check(&tools, latest_part, line_point))
			return (TRUE);
		else
			tools.i++;
	}
	return (FALSE);
}
