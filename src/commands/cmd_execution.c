/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_execution.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 13:30:09 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/27 15:28:16 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Creates a stat structure, checks what the current path is, and uses
	execve() to run the external executable that was requested. If the command
	is a directory, it prints an error message and exits.*/
void	exec_external(t_command *cmd, t_mshell *shell)
{
	char		*path;
	struct stat	sb;
	int			err;

	path = find_path(cmd->args[0], shell->env);
	if (!path)
	{
		err = handle_exec_error(cmd->args[0]);
		clear_child_and_exit(shell, err);
	}
	if (stat(path, &sb) == 0 && S_ISDIR(sb.st_mode))
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmd->args[0], 2);
		ft_putstr_fd(": Is a directory\n", 2);
		clear_child_and_exit(shell, 126);
	}
	execve(path, cmd->args, shell->env);
	err = errno;
	perror("execve");
	if (err == EACCES || err == EISDIR)
		clear_child_and_exit(shell, 126);
	if (err == ENOENT)
		clear_child_and_exit(shell, 127);
	clear_child_and_exit(shell, 1);
}

/*	Waits for last command in the pipeline to finish and saves exit code.
	Waits for all earlier commands in the pipeline to finish.*/
static void	wait_all(pid_t last_pid, t_mshell *shell)
{
	int	status;

	if (last_pid != -1)
	{
		waitpid(last_pid, &status, 0);
		if (WIFEXITED(status))
			shell->exit_code = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			shell->exit_code = 128 + WTERMSIG(status);
	}
	while (wait(NULL) > 0)
		;
}

/*	Returns the next pipe if it exists, otherwise returns NULL.*/
static int	*get_next_pipe(t_command *cmd, int *pip)
{
	if (cmd->next)
		return (pip);
	return (NULL);
}

/*	Forks a child process or runs a single builtin for one pipeline node.
	Handles parent-side pipe cleanup. Returns the child PID or -1.*/
static pid_t	exec_cmd_node(t_mshell *shell, t_command *cmd,
					int *prev_fd, int pip[2])
{
	pid_t	pid;

	pid = -1;
	if (cmd->args && cmd->args[0] && is_builtin(cmd->args[0])
		&& !cmd->next && *prev_fd == -1)
		exec_single_builtin(cmd, shell);
	else
	{
		pid = fork();
		if (pid == 0)
			exec_child(cmd, shell, *prev_fd, get_next_pipe(cmd, pip));
	}
	handle_parent(prev_fd, get_next_pipe(cmd, pip));
	return (pid);
}

/*	Executes the command line by iterating through each command in the list.
	Creates pipes between commands and handles parent and child processes.
	Waits for the last command to finish and saves its exit code.*/
void	execute_command(t_mshell *shell, t_command *cmd)
{
	int		prev_fd;
	int		pip[2];
	pid_t	pid;

	prev_fd = -1;
	pid = -1;
	shell->cmds_head = cmd;
	setup_signals_exec();
	while (cmd)
	{
		if (cmd->next && pipe(pip) == -1)
		{
			setup_signals();
			return (perror("pipe"));
		}
		pid = exec_cmd_node(shell, cmd, &prev_fd, pip);
		cmd = cmd->next;
	}
	wait_all(pid, shell);
	setup_signals();
}
