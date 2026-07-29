/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_memory.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 18:51:07 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/27 13:03:08 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Runs through the redirs list and frees each node, as well as the file.*/
static void	free_redirs(t_redir *redir)
{
	t_redir	*tmp;

	while (redir)
	{
		tmp = redir;
		redir = redir->next;
		free(tmp->file);
		free(tmp);
	}
}

/*	Runs through the commands list and frees each node, as well as the args
	(If present) and redirs.*/
void	free_commands(t_command *cmds)
{
	t_command	*tmp;

	while (cmds)
	{
		tmp = cmds;
		cmds = cmds->next;
		if (tmp->args)
			ft_free_str_array(tmp->args);
		free_redirs(tmp->redirs);
		free(tmp);
	}
}

/*	Acts as realloc() for the args array. Allocates memory for a new array of
	i + 2 size, copies all the old args and places the new one in the last slot.
	It then caps the array with a NULL terminator. Frees old array internally.*/
char	**resize_args(char **args, char *new_arg)
{
	int		i;
	char	**new_args;

	i = 0;
	while (args && args[i])
		i++;
	new_args = malloc(sizeof(char *) * (i + 2));
	if (!new_args)
		return (NULL);
	i = 0;
	while (args && args[i])
	{
		new_args[i] = args[i];
		i++;
	}
	new_args[i] = new_arg;
	new_args[i + 1] = NULL;
	if (args)
		free(args);
	return (new_args);
}

/*	Processes the raw *arg, expands variables as required, and adds it to the
	command's args array. Returns 1 on success, 0 on failure.*/
int	add_argument(t_command *cmd, char *arg, t_mshell *shell)
{
	char	*expanded;

	expanded = expand_variables(arg, shell);
	if (!expanded)
		return (0);
	if (expanded[0] == '\0')
	{
		free(expanded);
		return (1);
	}
	if (!split_expanded_arg(cmd, expanded))
	{
		free(expanded);
		return (0);
	}
	free(expanded);
	return (1);
}

/*	Frees all allocated memory in the child process and exits with the
	given code. It clears history, frees the environment and the entire
	command list.*/
void	clear_child_and_exit(t_mshell *shell, int code)
{
	if (shell->cmds_head)
		free_commands(shell->cmds_head);
	if (shell && shell->env)
		free_env(shell->env);
	rl_clear_history();
	exit(code);
}
