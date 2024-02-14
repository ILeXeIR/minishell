/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   environment.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/13 18:27:56 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/14 20:35:02 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_key_value(char *str, char **key, char **value)
{
	char	*sep;

	sep = ft_strchr(str, '=');
	if (sep == NULL || sep == str)
		return (1);
	*key = ft_substr(str, 0, sep - str);
	if (*key == NULL)
		return (2);
	*value = ft_strdup(sep + 1);
	if (*value != NULL)
		return (0);
	free(*key);
	return (2);
}

void	add_new_env(t_env **env_list, char *key, char *value)
{
	t_env	*new_env;

	new_env = (t_env *)malloc(sizeof(t_env));
	if (new_env == NULL)
	{
		free(key);
		free(value);
		clean_and_exit(2, env_list);
	}
	new_env->key = key;
	new_env->value = value;
	new_env->next = *env_list;
	*env_list = new_env;
}

t_env	*get_env(t_env **env_list, char *key)
{
	t_env	*env;

	env = *env_list;
	while (env != NULL)
	{
		if (ft_strcmp(env->key, key) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	*get_env_value(t_env **env_list, char *key)
{
	t_env	*env;

	env = get_env(env_list, key);
	if (env == NULL)
		return ("");
	return (env->value);
}

void	set_value_dup(t_env	*env, char *value, t_env **env_list)
{
	char	*new_value;

	new_value = ft_strdup(value);
	if (new_value == NULL)
		clean_and_exit(2, env_list);
	env->value = new_value;
}

void	set_env(t_env **env_list, char *key, char *value)
{
	t_env	*env;

	env = get_env(env_list, key);
	if (env == NULL)
		add_new_env(env_list, key, value);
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

void	free_env_list(t_env	**env_list)
{
	t_env	*env;

	while (*env_list != NULL)
	{
		env = *env_list;
		*env_list = env->next;
		free_env(env);
	}
}

void	delete_env(t_env **env_list, char *key)
{
	t_env	*env;
	t_env	*prev_env;

	env = *env_list;
	while (env != NULL)
	{
		if (ft_strcmp(env->key, key) == 0)
		{
			if (env == *env_list)
				*env_list = env->next;
			else
				prev_env->next = env->next;
			free_env(env);
			return ;
		}
		prev_env = env;
		env = env->next;
	}
}

void	clone_environment(char *envp[], t_env **env_list)
{
	char	*key;
	char	*value;

	*env_list = NULL;
	while (*envp != NULL)
	{
		if (get_key_value(*envp++, &key, &value) > 0)
			clean_and_exit(2, env_list);
		add_new_env(env_list, key, value);
	}
}
