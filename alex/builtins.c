/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   builtins.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/08 18:26:39 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/14 20:38:03 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	b_exit(char *input)
{
	free(input); // Need to change to clean_and_exit()
	ft_putstr_fd("exit\n", 2);
	exit(0);
}

static void	print_env_list(t_env **env_list, const char *format)
{
	t_env	*env;

	env = *env_list;
	while (env != NULL)
	{
		printf(format, env->key, env->value);
		env = env->next;
	}
}

void	b_env(t_env **env_list)
{
	print_env_list(env_list, "%s=%s\n");
}

void	b_pwd(void)
{
	char	cwd[PATH_MAX];

	if (getcwd(cwd, PATH_MAX) != NULL)
		printf("%s\n", cwd);
	else
		perror("pwd");
}

static void	change_env_pwds(t_env **env_list, char *old_path, char *new_path)
{
	t_env	*oldpwd;
	t_env	*pwd;

	oldpwd = get_env(env_list, "OLDPWD");
	pwd = get_env(env_list, "PWD");
	if (oldpwd != NULL)
	{
		free(oldpwd->value);
		if (pwd != NULL)
			oldpwd->value = pwd->value;
		else
			set_value_dup(oldpwd, old_path, env_list);
	}
	else if (pwd != NULL)
		free(pwd->value);
	if (pwd != NULL)
		set_value_dup(pwd, new_path, env_list);
}

void	b_cd(char *path, t_env **env_list)
{
	char	*new_path;
	char	old_path[PATH_MAX];
	char	cur_path[PATH_MAX];

	if (path == NULL || *path == '\0')
		new_path = ft_strdup(get_env_value(env_list, "HOME"));
	else if (*path == '~')
		new_path = ft_strjoin(get_env_value(env_list, "HOME"), path + 1);
	else
		new_path = ft_strdup(path);
	if (new_path == NULL)
		clean_and_exit(2, env_list);
	if (getcwd(old_path, PATH_MAX) == NULL)
		perror("cd");
	if (chdir(new_path) == -1)
		perror("cd"); // Need to change to clean_and_exit()
	free(new_path);
	if (getcwd(cur_path, PATH_MAX) == NULL)
		perror("cd");
	change_env_pwds(env_list, old_path, cur_path);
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

void	b_unset(t_env **env_list, char **args)
{
	while (args != NULL && *args != NULL)
		delete_env(env_list, *args++);
}

void	b_export(t_env **env_list, char **args)
{
	char	*key;
	char	*value;
	int		flag;

	if (args == NULL || *args == NULL)
	{
		print_env_list(env_list, "declare -x %s=\"%s\"\n");
		return ;
	}
	while (*args != NULL)
	{
		flag = get_key_value(*args++, &key, &value);
		if (flag == 0)
			set_env(env_list, key, value);
		else if (flag == 2)
			clean_and_exit(2, env_list);
	}
}
