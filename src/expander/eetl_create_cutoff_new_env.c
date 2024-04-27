/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eetl_create_cutoff_new_env.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/25 18:50:41 by rverhoev          #+#    #+#             */
/*   Updated: 2024/04/27 14:10:33 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

void	create_cutoff_and_move(t_parameter_pts_holder *p,
	t_quotes_part *latest_part, int cutoff_new_env)
{
	int	len;

	len = ft_strlen(latest_part->part) - cutoff_new_env;
	p->remaining_new_env = ft_substr
		(latest_part->part, cutoff_new_env, len);
	if (!p->remaining_new_env)
		clean_and_exit(MALLOC_ERROR, p->buffer);
	trim_str(cutoff_new_env, latest_part->part);
}

void	cutoff_and_move_new_env(t_parameter_pts_holder *p,
	t_quotes_part *latest_part)
{
	int	i;
	int	cutoff_new_env;

	i = 0;
	cutoff_new_env = -1;
	printf("pre_cutoff: %s \n", latest_part->part);
	while (latest_part->part[i] != '\0')
	{
		if (latest_part->part[i] == '$'
			&& (latest_part->part[i + 1] != ' '
				&& latest_part->part[i + 1] != '\t')) // && latest_part->part[i + 1] != '\0'
		{
			printf("check_cutoff: %s \n", latest_part->part);

			cutoff_new_env = i;
			break ;
		}
		i++;
	}
	if (cutoff_new_env != -1)
		create_cutoff_and_move(p, latest_part, cutoff_new_env);
}
