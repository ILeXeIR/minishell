/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   minishell.h                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/01 19:36:19 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/15 19:56:26 by alpetukh      ########   odam.nl         */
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

typedef enum e_bool
{
	FALSE = 0,
	TRUE = 1
}	t_bool;

typedef enum e_token_type
{
	IN = 0,
	HEREDOC = 1,
	PIPE = 2,
	APPEND = 3,
	OUT = 4,
	WORD = 99
}	t_token_type;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_lexer
{
	char			*word;
	t_token_type	token_type;
	struct s_lexer	*next;
}	t_lexer;

typedef struct s_command
{
	struct s_lexer		**arg_lst; // command itself and all arguments
	struct s_lexer		**in_lst; // for < and <<
	struct s_lexer		**out_lst; // for > and >>
	struct s_command	*next;
}	t_command;

void	b_exit(char *input);
void	b_env(t_env **env_list);
void	b_pwd(void);
void	b_cd(char *path, t_env **env_list);
void	b_echo(int new_line, char **args);
void	b_unset(t_env **env_list, char **args);
void	b_export(t_env **env_list, char **args);

void	add_new_env(t_env **env_list, char *key, char *value);
t_env	*get_env(t_env **env_list, char *key);
char	*get_env_value(t_env **env_list, char *key);
void	set_value_dup(t_env	*env, char *value, t_env **env_list);
void	set_env(t_env **env_list, char *key, char *value);
void	free_env_list(t_env	**env_list);
void	clone_environment(char *envp[], t_env **env_list);
void	delete_env(t_env **env_list, char *key);
int		get_key_value(char *str, char **key, char **value);

void	clean_and_exit(int code, t_env **env_list);

#endif