/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   environment.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: rverhoev <rverhoev@student.42.fr>            +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/13 18:27:56 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/04/08 18:39:54 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_key_value(char *env_str, char **key, char **value)
{
	char	*sep;

	sep = ft_strchr(env_str, '=');
	if (sep == NULL || sep == env_str)
		*key = ft_strdup(env_str);
	else
		*key = ft_substr(env_str, 0, sep - env_str);
	if (*key == NULL)
		return (MALLOC_ERROR);
	if (sep == NULL || sep == env_str)
		return (SUCCESS);
	*value = ft_strdup(sep + 1);
	if (*value != NULL)
		return (SUCCESS);
	free(*key);
	return (MALLOC_ERROR);
}

t_env	*create_env(t_buffer *buffer, char *key, char *value)
{
	t_env	*new_env;

	new_env = (t_env *)malloc(sizeof(t_env));
	if (new_env == NULL)
	{
		free(key);
		if (value != NULL)
			free(value);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
	new_env->key = key;
	new_env->value = value;
	new_env->string = NULL;
	new_env->next = NULL;
	return (new_env);
}

t_env	*add_new_env(t_buffer *buffer, char *key, char *value, char *env_str)
{
	t_env	*new_env;

	new_env = create_env(buffer, key, value);
	new_env->next = buffer->env_list;
	buffer->env_list = new_env;
	if (value != NULL)
	{
		new_env->string = ft_strdup(env_str);
		if (new_env->string == NULL)
			clean_and_exit(MALLOC_ERROR, buffer);
	}
	return (new_env);
}

t_env	*get_env(t_env *env_lst, char *key)
{
	t_env	*env;

	env = env_lst;
	while (env != NULL)
	{
		if (ft_strcmp(env->key, key) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	*get_env_value(t_env *env_lst, char *key, char *default_str)
{
	t_env	*env;

	env = get_env(env_lst, key);
	if (env == NULL || env->value == NULL)
		return (default_str);
	return (env->value);
}

void	set_env_value_dup(t_env	*env, char *value, t_buffer *buffer)
{
	size_t	len_key;
	size_t	len_value;

	if (value == NULL)
		return ;
	env->value = ft_strdup(value);
	if (env->value == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	len_key = ft_strlen(env->key);
	len_value = ft_strlen(env->value);
	env->string = (char *)malloc(len_key + len_value + 2);
	if (env->string == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	ft_strlcpy(env->string, env->key, len_key + 1);
	env->string[len_key] = '=';
	ft_strlcpy(env->string + len_key + 1, env->value, len_value + 1);
}

int	get_envp_index(char **envp, char *str)
{
	int	i;

	i = 0;
	while (envp[i] != NULL)
	{
		if (ft_strcmp(envp[i], str) == 0)
			return (i);
		i++;
	}
	return (-1);
}

int	set_env(t_buffer *buffer, char *key, char *value, char *env_str)
{
	t_env	*env;
	int		i;

	env = get_env(buffer->env_list, key);
	if (env == NULL)
	{
		add_new_env(buffer, key, value, env_str);
		if (value != NULL)
			return (1);
		return (0);
	}
	free(key);
	if (value != NULL)
	{
		if (env->value != NULL)
		{
			i = get_envp_index(buffer->envp, env->string);
			free(env->value);
		}
		else
			i = -1;
		if (env->string != NULL)
			free(env->string);
		env->value = value;
		env->string = ft_strdup(env_str);
		if (env->string == NULL)
			clean_and_exit(MALLOC_ERROR, buffer);
		if (i == -1)
			return (1);
		buffer->envp[i] = env->string;
	}
	return (0);
}

void	free_env(t_env *env)
{
	free(env->key);
	if (env->value != NULL)
		free(env->value);
	if (env->string != NULL)
		free(env->string);
	free(env);
}

void	free_env_value(t_env *env)
{
	if (env->value != NULL)
		free(env->value);
	if (env->string != NULL)
		free(env->string);
	env->value = NULL;
	env->string = NULL;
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
	if (buffer->envp != NULL)
		free(buffer->envp);
}

t_bool	delete_env(t_buffer *buffer, char *key)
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
			return (TRUE);
		}
		prev_env = env;
		env = env->next;
	}
	return (FALSE);
}

int	get_env_list_len(t_env *env)
{
	int	i;

	i = 0;
	while (env != NULL)
	{
		if (env->value != NULL)
			i++;
		env = env->next;
	}
	return (i);
}

void	get_envp_array(t_buffer *buffer)
{
	t_env	*env;
	int		len;

	if (buffer->envp != NULL)
		free(buffer->envp);
	env = buffer->env_list;
	len = get_env_list_len(env);
	buffer->envp = (char **)malloc((len + 1) * sizeof(char *));
	if (buffer->envp == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	buffer->envp[len--] = NULL;
	while (env != NULL)
	{
		if (env->value != NULL)
			buffer->envp[len--] = env->string;
		env = env->next;
	}
}

void	backup_env_vars(t_buffer *buffer)
{
	t_env	*var;
	char	*key;
	char	*value;

	var = get_env(buffer->env_list, "HOME");
	if (var == NULL || var->value == NULL)
		return ;
	key = ft_strdup(var->key);
	if (key == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	value = ft_strdup(var->value);
	if (value == NULL)
	{
		free(key);
		clean_and_exit(MALLOC_ERROR, buffer);
	}
	buffer->backup_env_list = create_env(buffer, key, value);
}

void	create_pwd(t_buffer *buffer)
{
	t_env	*env;
	char	*key;
	char	dir[PATH_MAX];

	key = ft_strdup("PWD");
	if (key == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	env = add_new_env(buffer, key, NULL, NULL);
	if (getcwd(dir, PATH_MAX) != NULL)
		set_env_value_dup(env, dir, buffer);
}

int	atoi_shlvl(char *str)
{
	int	res;

	res = 0;
	while (*str == ' ' || *str == '\t' || *str == '\n' || *str == '\v'
		|| *str == '\f' || *str == '\r')
		str++;
	if (*str == '+')
		str++;
	while ('0' <= *str && *str <= '9')
	{
		if (res <= 1000)
			res = res * 10 + (*str - '0');
		str++;
	}
	if (*str != '\0')
		return (0);
	return (res);
}

void	itoa_shlvl(int num, char *str)
{
	int		len;
	int		i;

	len = 1;
	i = num;
	while (i > 9)
	{
		len++;
		i /= 10;
	}
	i = 0;
	str[len] = '\0';
	while (len-- > 0)
	{
		str[len] = num % 10 + '0';
		num /= 10;
	}
}

void	env_shlvl_init(t_buffer *buffer)
{
	t_env	*env;
	char	*key;
	int		num;
	char	str[4];

	env = get_env(buffer->env_list, "SHLVL");
	if (env == NULL)
	{
		key = ft_strdup("SHLVL");
		if (key == NULL)
			clean_and_exit(MALLOC_ERROR, buffer);
		env = add_new_env(buffer, key, NULL, NULL);
		set_env_value_dup(env, "1", buffer);
		return ;
	}
	num = atoi_shlvl(env->value) + 1;
	if (num > 999)
		num = 1;
	itoa_shlvl(num, str);
	free_env_value(env);
	set_env_value_dup(env, str, buffer);
}

void	env_shlvl_set(t_buffer *buffer, char *new_value)
{
	t_env	*env;
	int		i;

	env = get_env(buffer->env_list, "SHLVL");
	if (ft_strcmp(env->value, new_value) == 0)
		return ;
	i = get_envp_index(buffer->envp, env->string);
	free_env_value(env);
	set_env_value_dup(env, new_value, buffer);
	buffer->envp[i] = env->string;
}

void	env_shlvl_export(t_buffer *buffer, char *str)
{
	int		num;
	char	new_value[4];

	num = atoi_shlvl(str);
	if (num > 1000)
		num = 1;
	else if (num > 0)
		num -= 1;
	itoa_shlvl(num, new_value);
	env_shlvl_set(buffer, new_value);
}

void	clone_environment(char *envp[], t_buffer *buffer)
{
	char	*key;
	char	*value;

	while (*envp != NULL)
	{
		key = NULL;
		value = NULL;
		if (get_key_value(*envp, &key, &value) == MALLOC_ERROR)
			clean_and_exit(MALLOC_ERROR, buffer);
		add_new_env(buffer, key, value, *envp);
		envp++;
	}
	if (get_env(buffer->env_list, "PWD") == NULL)
		create_pwd(buffer);
	env_shlvl_init(buffer);
	get_envp_array(buffer);
	backup_env_vars(buffer);
}

char	*get_home_path(t_buffer *buffer)
{
	char	*new_path;

	new_path = get_env_value(buffer->env_list, "HOME", NULL);
	if (new_path == NULL)
		new_path = get_env_value(buffer->backup_env_list, "HOME", "");
	return (new_path);
}
