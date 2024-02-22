/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   minishell.h                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: alpetukh <alpetukh@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/01 19:36:19 by alpetukh      #+#    #+#                 */
/*   Updated: 2024/02/22 19:57:29 by alpetukh      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <unistd.h>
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
	HEREDOC_RESOLVED = 5,
	WORD = 99
}	t_token_type;

typedef enum e_exit_code
{
	NOT_EXIT = -1,
	SUCCESS = 0,
	ERROR = 1,
	MALLOC_ERROR = 2,
	FUNC_ERROR = 3,
	TEMPFILE_ERROR = 4
}	t_exit_code;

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
	t_lexer				*arg_lst; // command itself and all arguments
	t_lexer				*in_lst; // for < and <<
	t_lexer				*out_lst; // for > and >>
	struct s_command	*next;
}	t_command;

typedef struct s_buffer
{
	t_env		*env_list;
	t_lexer		*lexer_list;
	t_command	*cmd_list;
	int			std_in;
	int			std_out;
	char		*err_msg;
}	t_buffer;

void	init_buffer(t_buffer *buffer);
void	free_array(char **array);
void	print_error(int code, char *err_msg);
void	clean_and_exit(t_exit_code code, t_buffer *buffer);

void	b_exit(char *input);
void	b_env(t_buffer *buffer);
void	b_pwd(void);
void	b_cd(char *path, t_buffer *buffer);
void	b_echo(int new_line, char **args);
void	b_unset(t_buffer *buffer, char **args);
void	b_export(t_buffer *buffer, char **args);

void	add_new_env(t_buffer *buffer, char *key, char *value);
t_env	*get_env(t_buffer *buffer, char *key);
char	*get_env_value(t_buffer *buffer, char *key);
void	set_value_dup(t_env	*env, char *value, t_buffer *buffer);
void	set_env(t_buffer *buffer, char *key, char *value);
void	free_env_list(t_buffer *buffer);
void	clone_environment(char *envp[], t_buffer *buffer);
void	delete_env(t_buffer *buffer, char *key);
int		get_key_value(char *str, char **key, char **value);

void	executor(t_buffer *buffer);

#endif
