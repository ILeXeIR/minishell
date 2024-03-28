/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   builtins.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: rverhoev <rverhoev@student.42.fr>            +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/08 18:26:39 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/03/28 13:36:07 by alpetukh      ########   odam.nl         */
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

// Need to check it
static void	change_env_pwds(t_buffer *buffer, char *old_path, char *new_path)
{
	t_env	*oldpwd;
	t_env	*pwd;

	oldpwd = get_env(buffer->env_list, "OLDPWD");
	pwd = get_env(buffer->env_list, "PWD");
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

int	get_path_to_oldpwd(t_buffer *buffer, char **new_path)
{
	*new_path = get_env_value(buffer->env_list, "OLDPWD", NULL);
	if (*new_path == NULL)
	{
		ft_putstr_fd("minishell: cd: OLDPWD not set\n", 2);
		buffer->exit_status = 1;
		return (ERROR);
	}
	printf("%s\n", *new_path);
	*new_path = ft_strdup(*new_path);
	return (SUCCESS);
}

int	check_dir_path(t_buffer *buffer, char *path)
{
	struct stat	file_info;

	if (stat(path, &file_info) != 0)
	{
		ft_putstr_fd("minishell: cd: ", 2);
		perror(path);
	}
	else if (!S_ISDIR(file_info.st_mode))
	{
		ft_putstr_fd("minishell: cd: ", 2);
		ft_putstr_fd(path, 2);
		ft_putstr_fd(": Not a directory\n", 2);
	}
	else if (access(path, X_OK) == 0)
		return (SUCCESS);
	else
	{
		ft_putstr_fd("minishell: cd: ", 2);
		perror(path);
	}
	buffer->exit_status = 1;
	return (ERROR);
}

// Don't need to allocate memory for new_path, but need to change empty with '.'
void	b_cd(t_buffer *buffer, t_lexer *arg_lst)
{
	char	*new_path;
	char	old_path[PATH_MAX];
	char	cur_path[PATH_MAX];

	new_path = NULL;
	if (arg_lst == NULL)
		new_path = ft_strdup(get_home_path(buffer));
	else if (arg_lst->next != NULL)
	{
		buffer->exit_status = 1;
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return ;
	}
	else if (*arg_lst->word == '\0')
		new_path = ft_strdup(".");
	else if (ft_strcmp(arg_lst->word, "-") == 0)
	{
		if (get_path_to_oldpwd(buffer, &new_path) == ERROR)
			return ;
	}
	else
		new_path = ft_strdup(arg_lst->word);
	if (new_path == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	if (check_dir_path(buffer, new_path) == ERROR || buffer->is_pipe == TRUE)
		return ;
	if (getcwd(old_path, PATH_MAX) == NULL)
		clean_and_exit(FUNC_ERROR, buffer);
	if (chdir(new_path) == -1)
	{
		buffer->exit_status = 1;
		perror("cd"); // Need to change to custom error printing
	}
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
