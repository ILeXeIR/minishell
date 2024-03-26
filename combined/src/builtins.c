/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   builtins.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: rverhoev <rverhoev@student.42.fr>            +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/08 18:26:39 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/03/26 20:22:58 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	atoi_exit_code(const char *str)
{
	int	res;
	int	sign;

	sign = 1;
	res = 0;
	while (*str == ' ' || *str == '\t' || *str == '\n' || *str == '\v'
		|| *str == '\f' || *str == '\r')
		str++;
	if (*str == '-')
		sign = -1;
	if (*str == '-' || *str == '+')
		str++;
	while ('0' <= *str && *str <= '9')
	{
		res = res * 10 + (*str - '0');
		str++;
	}
	if (*str != '\0')
		return (-1);
	res = res % 256;
	if (sign == -1 && res > 0)
		res = 256 - res;
	return (res);
}

void	b_exit(t_buffer *buffer, t_lexer *arg_lst)
{
	if (buffer->is_pipe == FALSE)
		ft_putstr_fd("exit\n", 2);
	if (arg_lst == NULL && buffer->is_pipe == FALSE)
		clean_and_exit(SUCCESS, buffer);
	else if (arg_lst == NULL)
		return ;
	buffer->exit_status = atoi_exit_code(arg_lst->word);
	if (buffer->exit_status == -1)
	{
		buffer->exit_status = 2;
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(arg_lst->word, 2);
		ft_putstr_fd(": numeric argument required\n", 2);
	}
	else if (arg_lst->next != NULL)
	{
		buffer->exit_status = 1;
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		return ;
	}
	if (buffer->is_pipe == FALSE)
		clean_and_exit(EXIT_BUILTIN, buffer);
}

void	b_env(t_buffer *buffer, t_lexer *arg_lst)
{
	char	**line;

	(void)arg_lst;
	line = buffer->envp;
	while (*line != NULL)
		printf("%s\n", *line++);
}

void	b_pwd(t_buffer *buffer, t_lexer *arg_lst)
{
	char	cwd[PATH_MAX];

	(void)buffer;
	(void)arg_lst;
	if (getcwd(cwd, PATH_MAX) != NULL)
		printf("%s\n", cwd);
	else
		perror("pwd");
}

static void	change_env_pwds(t_buffer *buffer, char *old_path, char *new_path)
{
	t_env	*oldpwd;
	t_env	*pwd;

	oldpwd = get_env(buffer, "OLDPWD");
	pwd = get_env(buffer, "PWD");
	if (oldpwd != NULL)
	{
		free(oldpwd->value);
		if (pwd != NULL)
			oldpwd->value = pwd->value;
		else
			set_value_dup(oldpwd, old_path, buffer);
	}
	else if (pwd != NULL)
		free(pwd->value);
	if (pwd != NULL)
		set_value_dup(pwd, new_path, buffer);
}

// int	try_new_path_from_env()
// {
// 	if (**new_path == '\0')
// 	{
// 		free(*new_path);
// 		return (ERROR);
// 	}

// 	return (SUCCESS);
// }


t_env	*get_env2(t_env *env_lst, char *key)
{
	t_env	*env;

	env = env_lst;
	while (env != NULL)
	{
		// printf("hello new: %s->%s en %s cool\n", env->key, env->value, key);
		if (ft_strcmp(env->key, key) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	*get_env_value2(t_env *env_lst, char *key)
{
	t_env	*env;

	env = get_env2(env_lst, key);
	if (env == NULL)
		return ("");
	return (env->value);
}

int	try_to_build_new_path(t_buffer *buffer, char	*env_str, char	**new_path)
{
	*new_path = ft_strdup(get_env_value(buffer, env_str));
	if (**new_path == '\0' && strcmp("HOME", env_str) == 0)
	{
		*new_path = ft_strdup(get_env_value2(buffer->backup_env_list, "HOME"));
	}
	if (*new_path == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	if (**new_path == '\0')
	{
		printf("cd: %s not set\n", env_str);
		free(*new_path);
		buffer->exit_status = 1;
		return (ERROR);
	}
	return (SUCCESS);
}
// printf("hello new: %s\n", get_env_value2(buffer->backup_env_list, "HOME"));

void	b_cd(t_buffer *buffer, t_lexer *arg_lst)
{
	char	*new_path;
	char	old_path[PATH_MAX];
	char	cur_path[PATH_MAX];

	if (arg_lst == NULL)
	{
		if (try_to_build_new_path(buffer, "HOME", &new_path) == ERROR)
			return ;
	}
	else if (arg_lst->next != NULL)
	{
		buffer->exit_status = 1;
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return ;
	}
	else if (*arg_lst->word == '\0')
		new_path = ft_strdup(".");
	else if (*arg_lst->word == '~')
	{
		if (try_to_build_new_path(buffer, "HOME", &new_path) == ERROR)
			return ;
	}
	else if (*arg_lst->word == '-')
	{
		if (try_to_build_new_path(buffer, "OLDPWD", &new_path) == ERROR)
			return ;
		printf("%s\n", new_path);
	}
	else
		new_path = ft_strdup(arg_lst->word);
	if (new_path == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	if (getcwd(old_path, PATH_MAX) == NULL)
		clean_and_exit(FUNC_ERROR, buffer);
	if (chdir(new_path) == -1)
		perror("cd"); // Need to change to custom error printing
	free(new_path);
	if (getcwd(cur_path, PATH_MAX) == NULL)
		clean_and_exit(FUNC_ERROR, buffer);
	change_env_pwds(buffer, old_path, cur_path);
}

t_bool	is_n_option(char *str)
{
	if (*str++ != '-')
		return (FALSE);
	while (*str == 'n')
		str++;
	if (*str == '\0')
		return (TRUE);
	return (FALSE);
}

void	b_echo(t_buffer *buffer, t_lexer *arg_lst)
{
	t_bool	n_option;

	(void)buffer;
	n_option = FALSE;
	while (arg_lst != NULL && is_n_option(arg_lst->word) == TRUE)
	{
		n_option = TRUE;
		arg_lst = arg_lst->next;
	}
	while (arg_lst != NULL)
	{
		printf("%s", arg_lst->word);
		arg_lst = arg_lst->next;
		if (arg_lst != NULL)
			printf(" ");
	}
	if (n_option == FALSE)
		printf("\n");
}

void	b_unset(t_buffer *buffer, t_lexer *arg_lst)
{
	int	res;

	if (buffer->is_pipe == TRUE)
		return ;
	res = 0;
	while (arg_lst != NULL && arg_lst->word != NULL)
	{
		res += delete_env(buffer, arg_lst->word);
		arg_lst = arg_lst->next;
	}
	if (res > 0)
		get_envp_array(buffer);
}

t_bool	check_export_key(char *str)
{
	if (ft_isalpha(*str) == 0 && *str != '_')
		return (FALSE);
	str++;
	while (*str != '=' && *str != '\0')
	{
		if (ft_isalnum(*str) == 0 && *str != '_')
			return (FALSE);
		str++;
	}
	return (TRUE);
}

static void	b_export_print(t_buffer *buffer)
{
	t_env	*env;

	env = buffer->env_list;
	while (env != NULL)
	{
		if (env->value != NULL)
			printf("declare -x %s=\"%s\"\n", env->key, env->value);
		else
			printf("declare -x %s\n", env->key);
		env = env->next;
	}
}

void	b_export(t_buffer *buffer, t_lexer *arg_lst)
{
	char	*key;
	char	*value;
	int		new_envs;

	if (arg_lst == NULL)
	{
		b_export_print(buffer);
		return ;
	}
	new_envs = 0;
	while (arg_lst != NULL)
	{
		if (check_export_key(arg_lst->word) == FALSE)
		{
			buffer->exit_status = 2;
			ft_putstr_fd("minishell: export: `", 2);
			ft_putstr_fd(arg_lst->word, 2);
			ft_putstr_fd("': not a valid identifier\n", 2);
		}
		else if (buffer->is_pipe == FALSE)
		{
			key = NULL;
			value = NULL;
			if (get_key_value(arg_lst->word, &key, &value) == MALLOC_ERROR)
				clean_and_exit(MALLOC_ERROR, buffer);
			new_envs += set_env(buffer, key, value, arg_lst->word);
		}
		arg_lst = arg_lst->next;
	}
	if (new_envs > 0)
		get_envp_array(buffer);
}
