/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   minishell.h                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/01 19:36:19 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/13 19:46:32 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <limits.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "libft/libft.h"

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

void	b_exit(char *input);
void	b_env(char *envp[]);
void	b_pwd(void);
void	b_cd(char *path);
void	b_echo(int new_line, char **args);

void	add_new_env(t_env **env_list, char *key, char *value);
void	free_env_list(t_env	**env_list);
void	clone_environment(char *envp[], t_env **env_list);
int		get_key_value(char *str, char **key, char **value);

#endif