/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 20:10:31 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/26 14:06:04 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Advances the index *i to the end of the current word in the expanded
	string, ignoring spaces that are enclosed within quotes.*/
static void	get_next_word(char *exp, int *i)
{
	char	q;

	q = 0;
	while (exp[*i])
	{
		ft_update_quote(exp[*i], &q);
		if (!q && ft_isspace(exp[*i]))
			break ;
		(*i)++;
	}
}

/*	Helper function to update the PWD environment variable every time
	that cd is ran.*/
void	update_pwd(t_mshell *shell)
{
	char	*list[3];
	char	cwd[PATH_MAX];

	if (getcwd(cwd, PATH_MAX))
	{
		list[0] = "export";
		list[1] = ft_strjoin("PWD=", cwd);
		list[2] = NULL;
		if (list[1])
		{
			builtin_export(shell, list);
			free(list[1]);
		}
	}
}

/*	Splits the expanded variable string by unquoted spaces. Extracts
	each word, removes its quotes, and appends it to cmd->args.
	Returns 1 on success, 0 on failure.*/
int	split_expanded_arg(t_command *cmd, char *exp)
{
	char	*t;
	int		i;
	int		s;

	i = 0;
	while (exp[i])
	{
		while (exp[i] && ft_isspace(exp[i]))
			i++;
		if (!exp[i])
			break ;
		s = i;
		get_next_word(exp, &i);
		t = ft_substr(exp, s, i - s);
		cmd->args = resize_args(cmd->args, remove_quotes(t));
		free(t);
		if (!cmd->args)
			return (0);
	}
	return (1);
}

/*	Checks if the given argument is a valid -n flag.
	Returns 1 if the argument is a valid -n flag, 0 otherwise.*/
int	is_valid_n_flag(char *arg)
{
	int	j;

	if (arg[0] != '-' || arg[1] != 'n')
		return (0);
	j = 1;
	while (arg[j])
	{
		if (arg[j] != 'n')
			return (0);
		j++;
	}
	return (1);
}

/*	Handles the tilde expansion in the given argument.*/
void	handle_tilde_expansion(char **new, char *arg, int *i, t_mshell *sh)
{
	if (arg[0] == '~' && (arg[1] == '\0' || arg[1] == '/'))
	{
		free(*new);
		if (env_var_exists("HOME", sh->env) != -1)
			*new = get_env_val("HOME", sh);
		else
			*new = ft_strdup("~");
		(*i)++;
	}
}
