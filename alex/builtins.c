/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   builtins.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/08 18:26:39 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/12 20:32:04 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	b_exit(char *input)
{
	free(input); // Need to change to clean_and_exit()
	printf("exit\n");
	exit(0);
}

void	b_env(char *envp[])
{
	while (*envp != NULL)
		printf("%s\n", *envp++);
}

void	b_pwd(void)
{
	char	cwd[PATH_MAX];

	if (getcwd(cwd, sizeof(cwd)) != NULL)
		printf("%s\n", cwd);
	else
		perror("pwd");
}

char	*safe_getenv(char *str)
{
	if (getenv(str) == NULL)
		return ("");
	return (getenv(str));
}

void	b_cd(char *path)
{
	char	*new_path;

	if (path == NULL || *path == '\0')
		new_path = ft_strdup(safe_getenv("HOME"));
	else if (*path == '~')
		new_path = ft_strjoin(safe_getenv("HOME"), path + 1);
	else
		new_path = ft_strdup(path);
	if (chdir(new_path) == -1)
		perror("cd"); // Need to change to clean_and_exit()
	free(new_path);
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
