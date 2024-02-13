/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   environment.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/13 18:27:56 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/13 20:43:43 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_key_value(char *str, char **key, char **value)
{
	char	*sep;
	size_t	len;

	sep = ft_strchr(str, '=');
	if (sep == NULL || sep == str)
		return (1);
	len = sep - str;
	*key = ft_substr(str, 0, len);
	if (*key == NULL)
		return (1);
	*value = ft_substr(str, len + 1, ft_strlen(str) - len - 1);
	if (*value != NULL)
		return (0);
	free(*key);
	return (1);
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

void	set_env(t_env *env, char *value)
{
	free(env->value);
	env->value = value;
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
