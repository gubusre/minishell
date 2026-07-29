/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 13:42:49 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/27 15:27:15 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
/*	Define PATH_MAX if not defined. Value of max length for a path variable.*/
# ifndef PATH_MAX
#  define PATH_MAX 4096
# endif
# include <stdio.h>
# include <stdlib.h>
# include <signal.h>
# include <sys/wait.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/stat.h>
# include <errno.h>
# include "../libft/libft.h"

/*Allowed global variable, used for the received signal.*/
extern volatile sig_atomic_t	g_signal;

/*Environment*/
typedef struct s_command		t_command;
typedef struct s_mshell
{
	char		**env;
	int			exit_code;
	int			should_exit;
	t_command	*cmds_head;
}	t_mshell;

/*Input*/
typedef struct s_input_info
{
	char		*line;
	int			*i;
	t_mshell	*shell;
}	t_input_info;

/*Commands*/
typedef enum e_redir_type
{
	REDIR_ERR,
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	REDIR_HEREDOC,
}	t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;
	char			*file;
	struct s_redir	*next;
}	t_redir;

typedef struct s_command
{
	char				**args;
	t_redir				*redirs;
	struct s_command	*next;
}	t_command;

/*Shell*/
void		loop_shell(t_mshell *shell);
int			init_shell(t_mshell *shell, char **env, int argc);
void		free_env(char **env);
void		free_commands(t_command *cmds);
int			add_argument(t_command *cmd, char *arg, t_mshell *shell);
void		clear_child_and_exit(t_mshell *shell, int code);
void		setup_signals(void);
void		setup_signals_exec(void);

/*Line tools*/
int			is_operator(char c);
int			is_numeric(char *str);
char		*get_next_token(char *line, int *idx);
int			get_operator_len(char *line);
int			get_word_len(char *line);
t_command	*parse_input(char *line, t_mshell *shell);
int			handle_redirections(t_redir *redirs);
char		*find_path(char *cmd, char **env);
void		ft_update_quote(char c, char *state);
char		*expand_variables(char *arg, t_mshell *shell);
char		*remove_quotes(char *arg);

/*Command tools*/
t_command	*new_command(void);
char		**resize_args(char **args, char *new_arg);
int			split_expanded_arg(t_command *cmd, char *exp);
void		exec_single_builtin(t_command *cmd, t_mshell *shell);
void		exec_child(t_command *cmd, t_mshell *shell, int prev_fd, int *pip);
void		handle_parent(int *prev_fd, int *pip);

/*Execution*/
int			handle_exec_error(char *cmd);
void		exec_external(t_command *cmd, t_mshell *shell);
void		exec_single_builtin(t_command *cmd, t_mshell *shell);
void		exec_builtin(t_mshell *shell, char **args);
void		execute_command(t_mshell *shell, t_command *cmd);

/*Environment*/
int			env_var_exists(char *var, char **env);
char		**add_env_var(char **envp, char *var);

/*Builtin copies / functions*/
int			is_builtin(char *cmd);
void		builtin_echo(t_mshell *shell, char **args);
void		builtin_cd(t_mshell *shell, char **args);
void		builtin_pwd(t_mshell *shell);
void		builtin_export(t_mshell *shell, char **args);
void		builtin_unset(t_mshell *shell, char **args);
void		builtin_env(t_mshell *shell);
void		builtin_exit(t_mshell *shell, char **args);

/*Builtin utils*/
int			is_valid_n_flag(char *arg);
void		handle_tilde_expansion(char **new, char *arg, int *i, t_mshell *sh);
char		*get_env_val(char *var, t_mshell *shell);
void		update_pwd(t_mshell *shell);

/*Redir utils*/
int			redir_token(t_command **curr, char *token, t_input_info *info);

#endif
