/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 10:09:31 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/23 12:29:55 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Extracts the next token (Operator, word, char, etc.) from the line
	starting at idx. It skips leading whitespaces and allocates memory for
	the returned token. Idx is updated after the token is extracted.
	Returns NULL on malloc failure or the end of the line is reached.*/
char	*get_next_token(char *line, int *idx)
{
	int		start;
	int		len;
	char	*token;

	while (line[*idx] && ft_isspace(line[*idx]))
		(*idx)++;
	if (!line[*idx])
		return (NULL);
	start = *idx;
	if (is_operator(line[*idx]))
		len = get_operator_len(line + *idx);
	else
		len = get_word_len(line + *idx);
	token = malloc(sizeof(char) * (len + 1));
	if (!token)
		return (NULL);
	ft_strlcpy(token, line + start, len + 1);
	*idx += len;
	return (token);
}
/* tokenizer ?¿ dos opciones palabras o operadores, needed aqui? o asignar
en la lista de cmd, si es operador o comand olo que sea? posible replanteazion
de eso para facilitar lo que aun no esta corregido? */
