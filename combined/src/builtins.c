/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   builtins.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: rverhoev <rverhoev@student.42.fr>            +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/08 18:26:39 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/03/19 20:28:08 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_exit_code(const char *str)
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

void	b_exit(t_buffer *buffer, t_command	*cmd, t_lexer *arg_lst)
{
	if (buffer->is_pipe == FALSE)
		ft_putstr_fd("exit\n", 2);
	if (arg_lst == NULL && buffer->is_pipe == FALSE)
		clean_and_exit(SUCCESS, buffer);
	else if (arg_lst == NULL)
		return ;
	buffer->exit_status = get_exit_code(arg_lst->word);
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

static void	print_env_list(t_buffer *buffer, const char *format)
{
	t_env	*env;

	env = buffer->env_list;
	while (env != NULL)
	{
		printf(format, env->key, env->value);
		env = env->next;
	}
}

void	b_env(t_buffer *buffer, t_command	*cmd, t_lexer *arg_lst)
{
	(void)arg_lst;
	print_env_list(buffer, "%s=%s\n");
}

void	b_pwd(t_buffer *buffer, t_command	*cmd, t_lexer *arg_lst)
{
	char	cwd[PATH_MAX];

	if (arg_lst != NULL)
	{
		printf("b_pwd: too many arguments\n");
		return ;
	}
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

int	try_to_build_new_path(t_buffer *buffer, char	*env_str, char	**new_path)
{
	*new_path = ft_strdup(get_env_value(buffer, env_str));
	if (*new_path == NULL)
		clean_and_exit(MALLOC_ERROR, buffer);
	if (**new_path == '\0') // in real bash, it still looks up home directory from somewhere like /etc/passwd
	{
		printf("cd: %s not set\n", env_str);
		free(*new_path);
		return (ERROR);
	}
	return (SUCCESS);
}

void	b_cd(t_buffer *buffer, t_command	*cmd, t_lexer *arg_lst)
{
	char	*new_path;
	char	old_path[PATH_MAX];
	char	cur_path[PATH_MAX];

	// printf("cd arg %p\n", arg_lst);
	if (arg_lst == NULL)
	{
		if (try_to_build_new_path(buffer, "HOME", &new_path) == ERROR)
			return ;
	}
	else if (arg_lst->next != NULL)
	{
		printf("b_cd: too many arguments\n");
		return ;
	}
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

static int	check_newline_flag(char *word)
{
	int	i;

	i = 0;
	if (word[i++] != '-')
		return (1);
	while (word[i] == 'n')
		i++;
	if (word[i] != '\0')
		return (1);
	return (0);
}

void	b_echo(t_buffer *buffer, t_command	*cmd, t_lexer *arg_lst)
{
	int	new_line;

	new_line = 1;
	if (arg_lst == NULL)
	{
		printf("\n");
		return ;
	}
	while (check_newline_flag(arg_lst->word) == 0)
	{
		new_line = 0;
		arg_lst = arg_lst->next;		
	}
	while (arg_lst != NULL && arg_lst->word != NULL)
	{
		printf("%s", arg_lst->word);
		if (arg_lst->word != NULL && arg_lst->next != NULL)
			printf(" ");
		arg_lst = arg_lst->next;
	}
	if (new_line == 1)
		printf("\n");
}

void	b_unset(t_buffer *buffer, t_command	*cmd, t_lexer *arg_lst)
{
	while (arg_lst != NULL && arg_lst->word != NULL)
	{
		delete_env(buffer, arg_lst->word);
		arg_lst = arg_lst->next;
	}
}

/*
	give arg_list->next to function
*/
void	b_export(t_buffer *buffer, t_command	*cmd, t_lexer *arg_lst)
{
	char		*key;
	char		*value;
	t_exit_code	code;

	if (arg_lst == NULL || arg_lst->word == NULL)
	{
		print_env_list(buffer, "declare -x %s=\"%s\"\n");
		return ;
	}
	while (arg_lst != NULL)
	{
		code = get_key_value(arg_lst->word, &key, &value);
		if (code == SUCCESS)
			set_env(buffer, key, value, NULL);
		else if (code == MALLOC_ERROR)
			clean_and_exit(MALLOC_ERROR, buffer);
		arg_lst = arg_lst->next;
	}
}
