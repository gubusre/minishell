/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_execution.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:03:23 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/25 13:54:40 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Calls the appropriate builtin function based on the command name.*/
void	exec_builtin(t_mshell *shell, char **args)
{
	if (ft_strncmp(args[0], "cd", 3) == 0)
		builtin_cd(shell, args);
	else if (ft_strncmp(args[0], "pwd", 4) == 0)
		builtin_pwd(shell);
	else if (ft_strncmp(args[0], "env", 4) == 0)
		builtin_env(shell);
	else if (ft_strncmp(args[0], "exit", 5) == 0)
		builtin_exit(shell, args);
	else if (ft_strncmp(args[0], "echo", 5) == 0)
		builtin_echo(shell, args);
	else if (ft_strncmp(args[0], "export", 7) == 0)
		builtin_export(shell, args);
	else if (ft_strncmp(args[0], "unset", 6) == 0)
		builtin_unset(shell, args);
}

/*	Executes builtins in cases where only one needs to be executed.*/
void	exec_single_builtin(t_command *cmd, t_mshell *shell)
{
	int	saved_std[2];

	saved_std[0] = dup(STDIN_FILENO);
	saved_std[1] = dup(STDOUT_FILENO);
	if (handle_redirections(cmd->redirs))
		exec_builtin(shell, cmd->args);
	else
		shell->exit_code = 1;
	dup2(saved_std[0], STDIN_FILENO);
	dup2(saved_std[1], STDOUT_FILENO);
	close(saved_std[0]);
	close(saved_std[1]);
}

/*	Checks if a given command is one of the builtin commands.*/
int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (ft_strncmp(cmd, "echo", 5) == 0)
		return (1);
	if (ft_strncmp(cmd, "cd", 3) == 0)
		return (1);
	if (ft_strncmp(cmd, "pwd", 4) == 0)
		return (1);
	if (ft_strncmp(cmd, "export", 7) == 0)
		return (1);
	if (ft_strncmp(cmd, "unset", 6) == 0)
		return (1);
	if (ft_strncmp(cmd, "env", 4) == 0)
		return (1);
	if (ft_strncmp(cmd, "exit", 5) == 0)
		return (1);
	return (0);
}
