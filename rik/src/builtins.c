/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 18:26:39 by alpetukh          #+#    #+#             */
/*   Updated: 2024/02/24 14:39:20 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <linux/limits.h>

void	b_exit(char *input)
{
	free(input); // Need to change to clean_and_exit()
	ft_putstr_fd("exit\n", 2);
	exit(0);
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

void	b_env(t_buffer *buffer)
{
	print_env_list(buffer, "%s=%s\n");
}

void	b_pwd(void)
{
	char	cwd[PATH_MAX];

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

void	b_cd(char *path, t_buffer *buffer)
{
	char	*new_path;
	char	old_path[PATH_MAX];
	char	cur_path[PATH_MAX];

	if (path == NULL || *path == '\0')
		new_path = ft_strdup(get_env_value(buffer, "HOME"));
	else if (*path == '~')
		new_path = ft_strjoin(get_env_value(buffer, "HOME"), path + 1);
	else
		new_path = ft_strdup(path);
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

void	b_echo(int new_line, char **args)
{
	while (args != NULL && *args != NULL)
	{
		printf("%s", *args++);
		if (*args != NULL)
			printf(" ");
	}
	if (new_line == 1)
		printf("\n");
}

void	b_unset(t_buffer *buffer, char **args)
{
	while (args != NULL && *args != NULL)
		delete_env(buffer, *args++);
}

void	b_export(t_buffer *buffer, char **args)
{
	char		*key;
	char		*value;
	t_exit_code	code;

	if (args == NULL || *args == NULL)
	{
		print_env_list(buffer, "declare -x %s=\"%s\"\n");
		return ;
	}
	while (*args != NULL)
	{
		code = get_key_value(*args++, &key, &value);
		if (code == SUCCESS)
			set_env(buffer, key, value);
		else if (code == MALLOC_ERROR)
			clean_and_exit(MALLOC_ERROR, buffer);
	}
}
