/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word_parsing.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/18 12:31:08 by rverhoev          #+#    #+#             */
/*   Updated: 2024/02/19 19:41:51 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// char	*check_get_env(t_buffer *buffer, char *key, int len)
// {
// 	t_env	*env;

// 	env = buffer->env_list;
// 	printf("%s\n", key);
// 	while (env != NULL)
// 	{
// 		// printf("input %s\n", key);
// 		// if (env == NULL)
// 		// 	return (NULL);
// 		printf("env %p \n len: %d\n", env, len);
// 		// printf("\n");

// 		// if (ft_strncmp(env->key, key, len) == 0)
// 		// 	return (env->value);
// 		env = env->next;
// 		// printf("after\n");
// 	}
// 	return (NULL);
// }

#define EXTRA_SIZE_FOR_SPACE 1
#define EXTRA_SIZE_FOR_TERMINATOR 1

void	try_expander(t_quotes_part **str_part_lst, t_buffer *buffer)
{
	t_quotes_part	*latest_part;
	int		i;

	if (*str_part_lst == NULL)
		return ;
	latest_part = strpart_lstlast(*str_part_lst);
	if (latest_part == NULL)
		return ;
	i = 0;
	printf("hello\n");
	while (latest_part->part[i] != '\0')
	{
		if (latest_part->part[i] == '$')
		{
			int	start = i;
			int	len;
			char	*expanded_str;
			i++;

			start = i;
			printf("start %s\n", &latest_part->part[i]);

			while (latest_part->part[i] != ' ' && latest_part->part[i] != '\0')
				i++;
			len = i - start;
			printf("%d\n", len);
			char	*compare_key = ft_substr(latest_part->part, start, len);
			expanded_str = get_env_value(buffer, compare_key);
			free(compare_key);
			compare_key = NULL;
			printf("expanded str %p\n", expanded_str);

			if (expanded_str[0] != '\0')
			{
				char *new_str = malloc(sizeof(char) * ((ft_strlen(expanded_str)) + ft_strlen(latest_part->part) + EXTRA_SIZE_FOR_TERMINATOR - len));
				printf("expanded str %s\n", expanded_str);
				ft_strlcpy(new_str, &latest_part->part[0], start);
				ft_strcat(new_str, expanded_str);
				ft_strcat(new_str, &latest_part->part[i]);
				free(latest_part->part);
				latest_part->part = new_str;
				printf("new str = %s\n", new_str);
			}
			else
			{
				// ft_strcpy(&latest_part->part[start - 1], &latest_part->part[i]);
			}
			return ;
 		}
		i++;
	}

}

/*
	how to handle quotes?
*/
int	try_quotes_str(char *line, int	*i, t_quotes_part	**str_part_lst, t_buffer *buffer)
{
	int				begin_quote;
	int				start;
	int				len;

	begin_quote = line[*i];
	(*i)++;
	start = *i;
	while (line[*i] != begin_quote)
	{
		if (line[*i] == '\0')
			return (END);//?? 
		(*i)++;
	}
	len = (*i) - start;
	(*i)++;
	if (len == 0)
		return (END);
	strpart_lstadd_back(str_part_lst, strpart_lstnew(ft_substr(line, start, len), begin_quote));
	return (0);
}

int	try_noquotes_str(char *line, int	*i, t_quotes_part	**str_part_lst, t_buffer *buffer)
{
	int	start;
	int	len;

	start = *i;
	while (ft_strchr(" <>|", line[*i]) == NULL && !(line[*i] == SINGLE_QUOTE || line[*i] == DOUBLE_QUOTE) && line[*i] != '\0')
		(*i)++;
	len = *i - start;
	if (len != 0)
		strpart_lstadd_back(str_part_lst, strpart_lstnew(ft_substr(line, start, len), NOQUOTES));
	return (0);
}

int	strpart_strlen(t_quotes_part *cur_str_part)
{
	int	str_len;

	str_len = 0;

	while (cur_str_part != NULL)
	{
		str_len += ft_strlen(cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	str_len++;
	return (str_len);
}

char *join_strparts(t_quotes_part *str_part_lst)
{
	int				str_len;
	char			*total_str;
	t_quotes_part	*cur_str_part;

	str_len = strpart_strlen(str_part_lst);
	total_str = malloc(sizeof(char) * str_len);
	if (!total_str)
		return ((char *)ALLOCFAIL);
	total_str[0] = '\0';
	cur_str_part = str_part_lst;
	while (cur_str_part != NULL)
	{
		ft_strcat(total_str, cur_str_part->part);
		cur_str_part = cur_str_part->next;
	}
	return (total_str);
}

