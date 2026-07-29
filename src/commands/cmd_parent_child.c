/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_parent_child.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/22 19:23:14 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/27 13:02:05 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	If prev_fd is not -1, there is a pipe from the previous cmd.
	If pip is not NULL, there is a pipe to the next cmd, so we close the read
	end of the pipe, and use dup2 to replace STDOUT with the write end.
	Then, we handle the redirections and execute the command.*/
void	exec_child(t_command *cmd, t_mshell *shell, int prev_fd, int *pip)
{
	if (prev_fd != -1)
	{
		dup2(prev_fd, STDIN_FILENO);
		close(prev_fd);
	}
	if (pip)
	{
		close(pip[0]);
		dup2(pip[1], STDOUT_FILENO);
		close(pip[1]);
	}
	if (!handle_redirections(cmd->redirs))
		clear_child_and_exit(shell, 1);
	if (!cmd->args || !cmd->args[0])
		clear_child_and_exit(shell, 0);
	if (is_builtin(cmd->args[0]))
	{
		exec_builtin(shell, cmd->args);
		clear_child_and_exit(shell, shell->exit_code);
	}
	exec_external(cmd, shell);
}

/*	Closes the previous pipe if -1, and saves the new prev_fd for the next
	command to use.*/
void	handle_parent(int *prev_fd, int *pip)
{
	if (*prev_fd != -1)
		close(*prev_fd);
	if (pip)
	{
		close(pip[1]);
		*prev_fd = pip[0];
	}
	else
		*prev_fd = -1;
}
