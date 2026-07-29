/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 12:38:14 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/25 11:44:05 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Allocates and initializes a new redirection object. It is given a type and
	a file. Returns NULL on failure.*/
static t_redir	*new_redir(t_redir_type type, char *file)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = type;
	redir->file = ft_strdup(file);
	if (!redir->file)
	{
		free(redir);
		return (NULL);
	}
	redir->next = NULL;
	return (redir);
}

/*	Appends a new redirection to the end of the *cmd's redirs list.
	If the command has no redirs, it sets the new redirection as the first.*/
static void	append_redirection(t_command *cmd, t_redir *new)
{
	t_redir	*last;

	if (!cmd->redirs)
		cmd->redirs = new;
	else
	{
		last = cmd->redirs;
		while (last->next)
			last = last->next;
		last->next = new;
	}
}

/*	Prepares and adds redirection objects (<, >, etc) to a command. It expands
	variables and removes quotes from the file name. Returns 1 on success, 0
	on failure.*/
static int	add_redirection(t_command *cmd, t_redir_type type,
		char *file, t_mshell *shell)
{
	t_redir	*new;
	char	*expanded;
	char	*clean_file;

	if (type == REDIR_HEREDOC)
		expanded = ft_strdup(file);
	else
		expanded = expand_variables(file, shell);
	if (!expanded)
		return (0);
	clean_file = remove_quotes(expanded);
	free(expanded);
	if (!clean_file)
		return (0);
	new = new_redir(type, clean_file);
	free(clean_file);
	if (!new)
		return (0);
	append_redirection(cmd, new);
	return (1);
}

/*	Returns the type of redirection based on the token.
	Returns REDIR_ERR (0) if the token is not a valid redirection.*/
t_redir_type	get_redir_type(char *token)
{
	if (ft_strncmp(token, ">>", 3) == 0)
		return (REDIR_APPEND);
	if (ft_strncmp(token, "<<", 3) == 0)
		return (REDIR_HEREDOC);
	if (ft_strncmp(token, ">", 2) == 0)
		return (REDIR_OUT);
	if (ft_strncmp(token, "<", 2) == 0)
		return (REDIR_IN);
	return (REDIR_ERR);
}

/*	When a redirection token is found, it gets the next token, checks if it's
	valid, and adds it to the command's redirs list. Returns 1 on success, 0
	on failure. This function catches bad syntax, like an empty next argument,
	or a token instead of a valid operator for next argument.*/
int	redir_token(t_command **curr, char *token, t_input_info *info)
{
	char			*next_tok;
	t_redir_type	type;

	type = get_redir_type(token);
	next_tok = get_next_token(info->line, info->i);
	if (!next_tok)
	{
		ft_putstr_fd("minishell: syntax error near "
			"unexpected token `newline'\n", 2);
		info->shell->exit_code = 2;
		return (0);
	}
	if (is_operator(next_tok[0]))
	{
		ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
		ft_putstr_fd(next_tok, 2);
		ft_putstr_fd("'\n", 2);
		info->shell->exit_code = 2;
		free(next_tok);
		return (0);
	}
	add_redirection(*curr, type, next_tok, info->shell);
	free(next_tok);
	return (1);
}
