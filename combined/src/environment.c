/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rikverhoeven <rikverhoeven@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/13 18:27:56 by alpetukh          #+#    #+#             */
/*   Updated: 2024/03/14 10:14:14 by rikverhoeve      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_exit_code	get_key_value(char *str, char **key, char **value)
{
	char	*sep;

	sep = ft_strchr(str, '=');
	if (sep == NULL || sep == str)
		return (ERROR);
	*key = ft_substr(str, 0, sep - str);
	if (*key == NULL)
		return (MALLOC_ERROR);
	*value = ft_strdup(sep + 1);
	if (*value != NULL)
		return (SUCCESS);
	free(*key);
	return (MALLOC_ERROR);
}

void	add_new_env(t_buffer *buffer, t_env **env_lst, char *key, char *value)
{
	t_env	*new_env;

	new_env = (t_env *)malloc(sizeof(t_env));
	if (new_env == NULL)
	{
		free(key);
		free(value);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
	new_env->key = key;
	new_env->value = value;
	new_env->next = *env_lst;
	*env_lst = new_env;
}

t_env	*get_env(t_buffer *buffer, char *key)
{
	t_env	*env;

	env = buffer->env_list;
	while (env != NULL)
	{
		if (ft_strcmp(env->key, key) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	*get_env_value(t_buffer *buffer, char *key)
{
	t_env	*env;

	env = get_env(buffer, key);
	if (env == NULL)
		return ("");
	return (env->value);
}

void	set_value_dup(t_env	*env, char *value, t_buffer *buffer)
{
	char	*new_value;

	new_value = ft_strdup(value);
	if (new_value == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	env->value = new_value;
}

void	set_env(t_buffer *buffer, char *key, char *value)
{
	t_env	*env;

	env = get_env(buffer, key);
	if (env == NULL)
		add_new_env(buffer, &buffer->env_list, key, value);
	else
	{
		free(env->value);
		env->value = value;
		free(key);
	}
}

void	free_env(t_env *env)
{
	free(env->key);
	free(env->value);
	free(env);
}

void	free_env_list(t_buffer *buffer)
{
	t_env	*env;

	while (buffer->env_list != NULL)
	{
		env = buffer->env_list;
		buffer->env_list = env->next;
		free_env(env);
	}
	while (buffer->backup_env_list != NULL)
	{
		env = buffer->backup_env_list;
		buffer->backup_env_list = env->next;
		free_env(env);
	}
}

void	delete_env(t_buffer *buffer, char *key)
{
	t_env	*env;
	t_env	*prev_env;

	env = buffer->env_list;
	while (env != NULL)
	{
		if (ft_strcmp(env->key, key) == 0)
		{
			if (env == buffer->env_list)
				buffer->env_list = env->next;
			else
				prev_env->next = env->next;
			free_env(env);
			return ;
		}
		prev_env = env;
		env = env->next;
	}
}

void	clone_environment(char *envp[], t_buffer *buffer)
{
	char		*key;
	char		*value;
	t_exit_code	code;

	while (*envp != NULL)
	{
		code = get_key_value(*envp++, &key, &value);
		if (code == MALLOC_ERROR)
			clean_and_exit(MALLOC_ERROR, buffer);
		else if (code == SUCCESS)
			add_new_env(buffer, &buffer->env_list, key, value);
	}
}
