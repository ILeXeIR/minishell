/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   builtins.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/08 18:26:39 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/09 20:24:10 by alpetukh      ########   odam.nl         */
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

void	b_cd(char *path)
{
	if (path == NULL || *path == '\0')
		path = getenv("HOME");
	if (chdir(path) == -1)
		perror("cd");
}
