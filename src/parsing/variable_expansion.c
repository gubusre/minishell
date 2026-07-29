/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variable_expansion.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:30:58 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/23 20:55:45 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	If the variable is not found, it returns an empty string. If the variable
	is found, it returns the value of the variable, mimicking bash.*/
char	*get_env_val(char *var, t_mshell *shell)
{
	int		i;
	int		len;
	char	*val;

	i = 0;
	len = ft_strlen(var);
	while (shell->env[i])
	{
		if (ft_strncmp(
				shell->env[i], var, len) == 0 && shell->env[i][len] == '=')
		{
			val = ft_strdup(shell->env[i] + len + 1);
			return (val);
		}
		i++;
	}
	return (ft_strdup(""));
}

/*	Skips over "$" and extracts the name of the variable.*/
static char	*get_var_value(char *arg, int *i, t_mshell *shell)
{
	int		k;
	char	*var;
	char	*val;

	(*i)++;
	k = *i;
	while (arg[*i] && (ft_isalnum(arg[*i]) || arg[*i] == '_'))
		(*i)++;
	var = ft_substr(arg, k, *i - k);
	val = get_env_val(var, shell);
	free(var);
	return (val);
}

/*	Handles the cases of $? and $, if it is not a named variable,
	returns NULL.*/
static char	*get_expansion_val(char *arg, int *i, t_mshell *shell)
{
	if (arg[*i + 1] == '?')
	{
		*i += 2;
		return (ft_itoa(shell->exit_code));
	}
	if (ft_isalnum(arg[*i + 1]) || arg[*i + 1] == '_')
		return (get_var_value(arg, i, shell));
	return (NULL);
}

/*	If $ is directly followed by quotes, it is not an expansion.
	If $ is followed by ? or an alphanumeric character or _, it is an expansion.
	Otherwise, it is a literal character.*/
static char	*process_char(char *arg, int *i, char quote, t_mshell *shell)
{
	char	*val;

	if (arg[*i] == '$' && quote == 0 && (arg[*i + 1] == '\''
			|| arg[*i + 1] == '\"'))
	{
		(*i)++;
		return (ft_strdup(""));
	}
	if (arg[*i] == '$' && quote != '\'' && (arg[*i + 1] == '?'
			|| ft_isalnum(arg[*i + 1]) || arg[*i + 1] == '_'))
		return (get_expansion_val(arg, i, shell));
	val = malloc(2);
	val[0] = arg[*i];
	val[1] = '\0';
	(*i)++;
	return (val);
}

/*	Main entry point for variable expansion. Creates a dynamically allocated
	string, and processes each character in the input string, appending the
	result to the new string, expansions included. Returns NULL on failure.*/
char	*expand_variables(char *arg, t_mshell *shell)
{
	char	*new;
	char	*val;
	int		i;
	char	quote;

	new = ft_strdup("");
	if (!new)
		return (NULL);
	i = 0;
	quote = 0;
	handle_tilde_expansion(&new, arg, &i, shell);
	while (arg[i])
	{
		ft_update_quote(arg[i], &quote);
		val = process_char(arg, &i, quote, shell);
		if (!val)
		{
			free(new);
			return (NULL);
		}
		new = ft_strjoin_free(new, val);
		if (!new)
			return (NULL);
	}
	return (new);
}
