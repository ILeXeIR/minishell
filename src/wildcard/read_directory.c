/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_directory.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/21 15:05:40 by rikverhoeve       #+#    #+#             */
/*   Updated: 2024/04/22 14:55:29 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "wildcard.h"

// int	check_for_hidden_file_pattern(t_asterix_pattern	*pattern)
// {
// 	if (pattern == NULL)
// 		return (FALSE);
// 	if ()
// 		return (FALSE);
// 	return 
// }

/**
 * read content of current directory and store it in linkedlist
 * sort list in alphabetical order
*/
void	read_current_directory_into_list(t_quotes_part	**content_list,
	t_buffer *buffer, t_asterix_pattern	*pattern)
{
	char			*current_dir_of_process;
	struct dirent	*dir_data;
	DIR				*dir_stream;
	char			*new_str;

	current_dir_of_process = (char *)malloc(sizeof(char) * PATH_MAX);
	if (!current_dir_of_process)
		clean_and_exit(MALLOC_ERROR, buffer);
	getcwd(current_dir_of_process, PATH_MAX);
	if (!current_dir_of_process)
		clean_and_exit(FUNC_ERROR, buffer);
	dir_stream = opendir(current_dir_of_process);
	dir_data = readdir(dir_stream);
	while (dir_data)
	{
		printf("dirdata: %s\n", dir_data->d_name);
		if (!(pattern->type != HIDDEN_FILES && dir_data->d_name[0] == '.')
			|| (pattern->type == HIDDEN_FILES && dir_data->d_name[0] == '.'))
		{
			new_str = ft_strdup(dir_data->d_name);
			if (!new_str)
				clean_and_exit(MALLOC_ERROR, buffer);
			strpart_lstadd_back(content_list, strpart_lstnew(new_str, 0, buffer));
		}
		dir_data = readdir(dir_stream);
	}
	sort_linked_list_alphabetical(content_list,
		0, 0, linked_list_size(*content_list));
	closedir(dir_stream);
	free(current_dir_of_process);
}
