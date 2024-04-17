/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rverhoev <rverhoev@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/01 19:36:19 by alpetukh          #+#    #+#             */
/*   Updated: 2024/04/17 18:16:42 by rverhoev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <linux/limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>
# include "../libft/libft.h"
# include "debug_functions/debug.h"

# define END -10 // What is it?
# define ALLOCFAIL -11 // What is it?
# define SYNTAX_ERROR 2
# define EXIT -10

extern int	g_signal;

typedef enum e_bool
{
	FALSE = 0,
	TRUE = 1
}	t_bool;

typedef enum e_expand_code
{
	EXPANDED,
	NOT_EXPANDED
}	t_expand_code;

typedef enum e_wildcard_code
{
	NOT_MATCHING,
	MATCHING,
	ONLY_CURRENT_DIRECTORY_PATTERN,
	MULTI_DIRECTORY_PATTERN,
	ABSOLUTE_DIRECTORY_PATTERN
}	t_wildcard_code;

typedef enum e_token_type
{
	IN = 0,
	HEREDOC = 1,
	APPEND = 2,
	OUT = 3,
	PIPE = 4,
	NONE = 5,
	HEREDOC_RESOLVED = 8,
	WORD = 99,
	AND_OPERATOR = 6,
	OR_OPERATOR = 7,
	NO_OPERATOR = 8,
	PARENTHESIS_BEGIN = 9,
	PARENTHESIS_END = 10,
	NEW_LINE = 11
}	t_token_type;

typedef enum e_exit_code
{
	EXIT_BUILTIN = -2,
	NOT_EXIT = -1,
	SUCCESS = 0,
	ERROR = 1,
	MALLOC_ERROR = 2,
	FUNC_ERROR = 3,
	TEMPFILE_ERROR = 4
}	t_exit_code;

typedef enum e_strpart_type
{
	NOQUOTES = 0,
	SINGLE_QUOTE = '\'',
	DOUBLE_QUOTE = '\"'
}	t_strpart_type;

typedef enum e_sig_mode
{
	INTERACTIVE,
	EXECUTION,
	HEREDOC_PARENT,
	HEREDOC_CHILD
}	t_sig_mode;

typedef enum e_parenthesis
{
	NO_PARE,
	FOUND_PARE,
	OPEN,
	CLOSED,
	SPACE_FOR_NEW_CMD = 1,
	SPACE_FOR_NULL_TERM = 1,
	NONE_DECREMENTED = 0,
	DECREMENTED = 1
}	t_parenthesis;

typedef struct s_insert_expand_tools
{
	int	len;
	int	start;
	int	i;
}	t_insert_expand_tools;

typedef struct s_quotes_part
{
	t_strpart_type			type;
	char					*part;
	struct s_quotes_part	*next;
	t_bool					shifted_due_to_env_lex_expand;
}	t_quotes_part;

typedef struct s_env
{
	char			*key;
	char			*value;
	char			*string;
	struct s_env	*next;
}	t_env;

typedef struct s_lexer
{
	char			*word;
	t_token_type	token_type;
	struct s_lexer	*next;
	t_bool			expanded_from_env;
}	t_lexer;

typedef struct s_command
{
	t_lexer				*arg_lst;
	t_lexer				*in_lst;
	t_lexer				*out_lst;
	struct s_command	*next;
	void				(*builtin)();
	t_token_type		operator;
	int					cmd_group_len;
	int					parenthesis_cnt_personal;
	int					parenthesis_status;
}	t_command;

typedef struct s_buffer
{
	t_env				*env_list;
	t_env				*backup_env_list;
	t_lexer				*lexer_list;
	t_command			*cmd_list;
	int					std_in;
	int					std_out;
	int					pipefd_in;
	int					exit_status;
	int					exit_status_saved;
	char				*err_msg;
	t_lexer				**lex_ptrs;
	t_command			**starting_cmd_of_group_ptr_array;
	int					cmd_group_logic_status;
	int					cmd_group_temporary_cnt;
	int					starting_cmd_of_groups_index;
	char				**envp;
	int					is_pipe;
	int					is_child;
	struct sigaction	ctrl_c;
	struct sigaction	ctrl_back_slash;
}	t_buffer;

// cleaner.c
void	print_error(int code, char *err_msg);
void	clean_and_exit(t_exit_code code, t_buffer *buffer);

// signals.c
void	define_signals(t_buffer *buffer, t_sig_mode mode);

// builtins/b_cd.c
void	b_cd(t_buffer *buffer, t_lexer *arg_lst);

// builtins/b_export.c
void	b_export(t_buffer *buffer, t_lexer *arg_lst);

// builtins/builtins_others.c
void	b_echo(t_buffer *buffer, t_lexer *arg_lst);
void	b_env(t_buffer *buffer, t_lexer *arg_lst);
void	b_exit(t_buffer *buffer, t_lexer *arg_lst);
void	b_pwd(t_buffer *buffer, t_lexer *arg_lst);
void	b_unset(t_buffer *buffer, t_lexer *arg_lst);

// builtins/builtins_utils.c
int		atoi_exit_code(const char *str);
void	b_cd_error(t_buffer *buffer);
void	b_exit_error(t_buffer *buffer, char *arg_str);
t_bool	is_n_option(char *str);

// environment/env_create_and_change.c
t_env	*add_new_env(t_buffer *buffer, char *key, char *value, char *env_str);
t_env	*create_env(t_buffer *buffer, char *key, char *value);
void	set_env_value_dup(t_env	*env, char *value, t_buffer *buffer);
int		set_env(t_buffer *buffer, char *key, char *value, char *env_str);

// environment/env_delete_and_free.c
void	free_env_list(t_buffer *buffer);
void	free_env_value(t_env *env);
t_bool	delete_env(t_buffer *buffer, char *key);

// environment/env_get.c
t_env	*get_env(t_env *env_lst, char *key);
char	*get_env_value(t_env *env_lst, char *key, char *default_str);
int		get_envp_index(char **envp, char *str);
int		get_key_value(char *env_str, char **key, char **value);
char	*get_home_path(t_buffer *buffer);

// environment/init_environment.c
void	clone_environment(char *envp[], t_buffer *buffer);
void	get_envp_array(t_buffer *buffer);

// environment/shlvl.c
void	env_shlvl_init(t_buffer *buffer);
void	env_shlvl_set(t_buffer *buffer, char *new_value);
void	env_shlvl_export(t_buffer *buffer, char *str);

// executor/command_execute.c
pid_t	exec_command(t_lexer *lexer_arg, t_command *cmd, t_buffer *buffer);

// executor/command_prepare.c
char	*get_command(char *cmd, t_buffer *buffer);
char	**get_args_array(t_lexer *lexer);
void	cmd_malloc_error_check(t_buffer *buffer, char *cmd, char **cmd_args);

// executor/executor_main.c
void	executor(t_buffer *buffer);

// executor/executor_utils.c
void	replace_std_fd(int fd, int std_fd, t_buffer *buffer);
t_bool	get_last_child_status(pid_t pid, t_buffer *buffer);
t_bool	is_cmd_in_pipe(t_command *cmd);
void	free_array(char **array);
char	*get_temp_filename(int i, t_buffer *buffer);

// executor/heredoc.c
void	resolve_heredocs(t_buffer *buffer);

// executor/input_output.c
void	set_input(t_lexer *lexer_in, t_buffer *buffer);
void	set_output(t_lexer *lexer_out, t_buffer *buffer, int fd_out);

// Rik's functions
int				lexer(char *line, t_buffer *buffer);
t_wildcard_code	scan_and_try_wildcard(char *total_expanded_str, t_buffer *buffer, t_bool str_is_from_a_lex);
char			*join_strparts(t_quotes_part *str_part_lst, t_buffer *buffer, int *wild_card_quotes_check);
int				strpart_strlen(t_quotes_part *cur_str_part, int except_last);
int				try_noquotes_str(char *line, int *i, t_quotes_part **str_part_lst, t_buffer *buffer);
int				try_quotes_str(char *line, int *i, t_quotes_part **str_part_lst, t_buffer *buffer);
void			expand_str(char	**target_to_expand_ptr, char *str2, t_buffer *buffer);

t_lexer	**save_lex_ptrs(t_lexer *lexer, t_buffer *buffer);
t_lexer	*lex_lstnew(char *word, int token, t_buffer *buffer);
void	lex_lstadd_back(t_lexer **lst, t_lexer *new);
t_lexer	*lex_lstlast(t_lexer *lst);
void	join_strparts_normally(t_quotes_part	*str_part_lst, t_buffer *buffer);
char	*join_strparts_except_last(t_quotes_part *str_part_lst, t_buffer *buffer, int *wild_card_quotes_check);

void	free_lex_ptrs(t_buffer *buffer);
int		lex_size(t_lexer *lex_node);
int		cmd_lex_size(t_lexer *lex_node);
void	error_message(int error_type, int type, t_lexer *lex);

void			strpart_lstadd_back(t_quotes_part **lst, t_quotes_part *new);
t_quotes_part	*strpart_lstlast(t_quotes_part *lst);
t_quotes_part	*strpart_lstnew(char *str, int quote_type, t_buffer *buffer);
int				strpart_lst_size(t_quotes_part *node);

void	try_expander(t_quotes_part **str_part_lst, t_buffer *buffer, char *line_point);
int		try_env_expand_to_lex_nodes(t_insert_expand_tools	*tools, char	*expanded_str,
		t_quotes_part	*latest_part, t_quotes_part **str_part_lst, t_buffer *buffer);
void	insert_expanded_str(char	*expanded_str, t_quotes_part	*latest_part, t_insert_expand_tools	*tools, t_buffer *buffer);
void	init_index_tools(t_insert_expand_tools	*tools);

void	parser(t_command **command_lst, t_lexer **lex_lst, t_buffer *buffer);
int		check_group_cnts(t_buffer *buffer, t_lexer **lex_current);

void		lexnode_to_redir_lst(t_lexer **redir_lst, t_lexer **lex_current);
t_command	*cmd_lstnew(char **args, int token, t_buffer *buffer);

#endif
