/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/22 19:05:13 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/25 14:06:38 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Checks if the command is a path of any kind. Checks if
	the file exists and system has access to it internally. Returns a copy of
	*cmd if it is, NULL otherwise.*/
static char	*check_absolute_path(char *cmd)
{
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	return (NULL);
}

/*	Joins a directory and a command into a full string, handling memory,
	allowing for the caller to free this after executing it.*/
static char	*join_path(char *dir, char *cmd)
{
	char	*part_path;
	int		len1;
	int		len2;
	int		k;
	int		m;

	len1 = ft_strlen(dir);
	len2 = ft_strlen(cmd);
	part_path = malloc(len1 + len2 + 2);
	if (!part_path)
		return (NULL);
	k = 0;
	m = 0;
	while (m < len1)
		part_path[k++] = dir[m++];
	part_path[k++] = '/';
	m = 0;
	while (m < len2)
		part_path[k++] = cmd[m++];
	part_path[k] = '\0';
	return (part_path);
}

/*	Searches for a given executable in the paths. Uses stat() to check if
	the found result exists, and whether it is a directory.*/
static char	*try_find_in_paths(char *cmd, char **paths)
{
	char		*path;
	int			i;
	struct stat	sb;

	i = 0;
	while (paths[i])
	{
		path = join_path(paths[i], cmd);
		if (path && access(path, X_OK) == 0)
		{
			if (stat(path, &sb) == 0 && !S_ISDIR(sb.st_mode))
			{
				ft_free_str_array(paths);
				return (path);
			}
		}
		free(path);
		i++;
	}
	ft_free_str_array(paths);
	return (NULL);
}

/*	Searches for the path variable, returns NULL if not present. Returns
	freeable array containing the path if found.*/
static char	**get_env_paths(char **env)
{
	int	i;

	i = 0;
	while (env[i] && ft_strncmp(env[i], "PATH=", 5) != 0)
		i++;
	if (!env[i])
		return (NULL);
	return (ft_split(env[i] + 5, ':'));
}

/*	Check if a function is in the PATH. If not, retrieves path
	function, searches for its executable, and returns its path if found.
	Will return NULL if it is not found.*/
char	*find_path(char *cmd, char **env)
{
	char	**paths;
	char	*abs_path;

	if (!cmd || !*cmd)
		return (NULL);
	abs_path = check_absolute_path(cmd);
	if (abs_path)
		return (abs_path);
	if (ft_strchr(cmd, '/'))
		return (NULL);
	paths = get_env_paths(env);
	if (!paths)
		return (NULL);
	return (try_find_in_paths(cmd, paths));
}
