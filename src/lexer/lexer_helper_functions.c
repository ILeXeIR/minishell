/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_functions.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 20:14:14 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/18 20:31:00 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

/**
 * or if its space
*/
int	check_non_printable(char *line)
{
	int	i;

	i = 0;
	while (line[i] != '\0')
	{
		if (ft_isprint(line[i]) == TRUE && line[i] != ' ')
			return (FALSE);
		i++;
	}
	return (TRUE);
}

void	clear_part_lst(t_quotes_part *str_part_lst)
{
	t_quotes_part	*tmp;

	while (str_part_lst != NULL)
	{
		tmp = str_part_lst->next;
		if (str_part_lst->part != NULL)
			free(str_part_lst->part);
		free(str_part_lst);
		str_part_lst = tmp;
	}
}

/**
 * target ptr will be replaced by expanded
*/
void	expand_str(char	**target_to_expand_ptr, char *str2, t_buffer *buffer)
{
	char	*target_tmp_str;

	(void)buffer;
	target_tmp_str = ft_strdup(*target_to_expand_ptr);
	free(*target_to_expand_ptr);
	*target_to_expand_ptr = ft_strjoin_v2(target_tmp_str, str2);
	free(target_tmp_str);
}
