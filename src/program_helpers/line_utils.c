/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 12:28:02 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/23 14:35:57 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Checks if a string is a valid number.
	Returns 1 if the string is a valid number, 0 otherwise.*/
int	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

/*	Returns 1 if the character is an operator, 0 otherwise.*/
int	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

/*	Helper function for the program to know if it is inside a quote.*/
void	ft_update_quote(char c, char *state)
{
	if (c == '\'' || c == '\"')
	{
		if (*state == 0)
			*state = c;
		else if (*state == c)
			*state = 0;
	}
}

/*	Returns the length of the next word in *line.
	A word is defined as a sequence of characters that are not
	operators or whitespace.*/
int	get_word_len(char *line)
{
	int		i;
	char	quote;

	i = 0;
	quote = 0;
	while (line[i])
	{
		ft_update_quote(line[i], &quote);
		if (!quote && is_operator(line[i]))
			break ;
		if (!quote && ft_isspace(line[i]))
			break ;
		i++;
	}
	return (i);
}

/*	This current code and what uses it is prone to failure since there
	are no checks on whether the passed input is valid (For example,
	the oprators could be something like >< which if passed
	could cause issues.)*/
int	get_operator_len(char *line)
{
	if (!line || !*line)
		return (0);
	if (line[0] == '>' && line[1] == '>')
		return (2);
	if (line[0] == '<' && line[1] == '<')
		return (2);
	return (1);
}
