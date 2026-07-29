/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_removal.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:40:02 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/23 15:07:45 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Helper function that decides if a character is a literal and should be
	copied, or if it is an inactive quote that should be copied. It will not
	copy active quotes.*/
static int	should_copy_char(char c, char *quote)
{
	char	prev_quote;

	prev_quote = *quote;
	ft_update_quote(c, quote);
	if (*quote != prev_quote)
		return (0);
	return (1);
}

/*	Creates a dynamically allocated string, checks if each character should be
	copied or not, distinguishing between active and inactive quotes.*/
char	*remove_quotes(char *arg)
{
	char	*new;
	int		i;
	int		j;
	char	quote;

	new = malloc(ft_strlen(arg) + 1);
	if (!new)
		return (NULL);
	i = 0;
	j = 0;
	quote = 0;
	while (arg[i])
	{
		if (should_copy_char(arg[i], &quote))
			new[j++] = arg[i];
		i++;
	}
	new[j] = '\0';
	return (new);
}
