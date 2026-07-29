/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_functions.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:20:58 by ncarrera          #+#    #+#             */
/*   Updated: 2026/03/26 14:05:54 by ncarrera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*	Checks and handles the -n flag and prints the arguments one by one.*/
void	builtin_echo(t_mshell *shell, char **args)
{
	int	i;
	int	n_flag;

	(void)shell;
	i = 1;
	n_flag = 0;
	while (args[i] && is_valid_n_flag(args[i]))
	{
		n_flag = 1;
		i++;
	}
	while (args[i])
	{
		ft_putstr_fd(args[i], 1);
		if (args[i + 1])
			ft_putchar_fd(' ', 1);
		i++;
	}
	if (!n_flag)
		ft_putchar_fd('\n', 1);
	shell->exit_code = 0;
}

/*	Searches for and changes the working directory of minishell to $HOME.
	This function is called when the user types 'cd' without any arguments.
	chdir(shell->env[i] + 5) skips "HOME=" from the local copy of the list.*/
static void	cd_home(t_mshell *shell)
{
	int	i;

	i = env_var_exists("HOME", shell->env);
	if (i != -1)
	{
		if (chdir(shell->env[i] + 5) != 0)
		{
			perror("cd");
			shell->exit_code = 1;
		}
		else
			shell->exit_code = 0;
	}
	else
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", 2);
		shell->exit_code = 1;
	}
}

/*	Changes the working directory to the one provided as an argument.
	If no argument is passed, it will cd to $HOME.*/
void	builtin_cd(t_mshell *shell, char **args)
{
	if (!args[1])
		cd_home(shell);
	else if (args[1] && args[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		shell->exit_code = 1;
		return ;
	}
	else
	{
		if (chdir(args[1]) != 0)
		{
			perror("cd");
			shell->exit_code = 1;
		}
		else
		{
			shell->exit_code = 0;
			update_pwd(shell);
		}
	}
}

/*	Uses getcwd to retrieve and print the current working directory.
	If getcwd fails, it prints an error message and sets the exit code to 1.*/
void	builtin_pwd(t_mshell *shell)
{
	char	cwd[PATH_MAX];

	if (getcwd(cwd, PATH_MAX))
	{
		ft_putstr_fd(cwd, 1);
		ft_putchar_fd('\n', 1);
		shell->exit_code = 0;
	}
	else
	{
		perror("pwd");
		shell->exit_code = 1;
	}
}

/*	Bash, when exiting, prints 'exit' to stderr. It will also only print it
	if the shell is running in interactive mode, so things like scripts will
	not trigger the exit printing.*/
void	builtin_exit(t_mshell *shell, char **args)
{
	if (isatty(STDIN_FILENO))
		ft_putstr_fd("exit\n", 2);
	if (args[1])
	{
		if (!is_numeric(args[1]))
		{
			ft_putstr_fd("minishell: exit: ", 2);
			ft_putstr_fd(args[1], 2);
			ft_putstr_fd(": numeric argument required\n", 2);
			shell->exit_code = 2;
			shell->should_exit = 1;
			return ;
		}
		if (args[2])
		{
			ft_putstr_fd("minishell: exit: too many arguments\n", 2);
			shell->exit_code = 1;
			return ;
		}
		shell->exit_code = ft_atoi(args[1]);
	}
	shell->should_exit = 1;
}
