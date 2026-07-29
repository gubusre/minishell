/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/22 18:30:06 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/26 12:11:00 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Allows to update any var with an ID while handling memory automatically */
static char	**update_env_var(char **env, int idx, char *var)
{
	free(env[idx]);
	env[idx] = ft_strdup(var);
	return (env);
}

/*	Checks if the given string is a valid identifier for an env variable.
	(Must start with an alpha or underscore, and can only contain alphanumeric
	characters and underscores after that).*/
static int	is_valid_identifier(char *str)
{
	int	i;

	if (!str || !*str)
		return (0);
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

/*	If the variable exists, it is updated. Otherwise, new memory is allocated
	for the new variable and added to the env list.*/
static void	export_arg(t_mshell *shell, char *arg)
{
	int	idx;

	if (!is_valid_identifier(arg))
	{
		ft_putstr_fd("minishell: export: `", 2);
		ft_putstr_fd(arg, 2);
		ft_putstr_fd("': not a valid identifier\n", 2);
		shell->exit_code = 1;
	}
	else
	{
		idx = env_var_exists(arg, shell->env);
		if (idx >= 0)
		{
			if (ft_strchr(arg, '='))
				shell->env = update_env_var(shell->env, idx, arg);
		}
		else
			shell->env = add_env_var(shell->env, arg);
		shell->exit_code = 0;
	}
}

/* If no arguments are provided, prints the entire env list in the format
   env, otherwise it will add the arguments to the env list*/
void	builtin_export(t_mshell *shell, char **args)
{
	int	i;

	if (!args[1])
	{
		builtin_env(shell);
		return ;
	}
	i = 1;
	while (args[i])
	{
		export_arg(shell, args[i]);
		i++;
	}
}
