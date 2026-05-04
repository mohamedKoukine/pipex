/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkaoukin <mkaoukin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 12:07:37 by mkaoukin          #+#    #+#             */
/*   Updated: 2024/06/12 12:18:51 by mkaoukin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	ft_exit(int l, char *s, char *err)
{
	int	i;

	i = 0;
	if (l == 0)
		exit (0);
	else
	{
		write (2, "pipex: ", 7);
		write (2, s, ft_strlen(s, 0));
		write (2, ": ", 2);
		write (2, err, ft_strlen(err, 0));
		exit (l);
	}
}

void	command3(t_fd	*fd, char **av, char **env, int i)
{
	char	**cmd2;
	int		id;

	id = fork();
	if (id == -1)
		ft_exit(1, "error", "ERROR FORK()\n");
	if (id == 0)
	{
		parsing_b(av, env, fd, i);
		if (ft_strcmp(av[1], "here_doc") == 0)
			fd->file = open(av[i + 1], O_RDWR | O_CREAT | O_APPEND, 0777);
		else
			fd->file = open(av[i + 1], O_RDWR | O_CREAT | O_TRUNC, 0777);
		if (fd->file < 0)
			ft_exit(1, "error", "ERROR IN OUTFILE\n");
		cmd2 = ft_split(av[i], ' ');
		dup2(fd->file, STDOUT_FILENO);
		close (fd->file);
		if (execve(fd->path1, cmd2, env) == -1)
			ft_exit(1, av[i], "command not found\n");
	}
}
