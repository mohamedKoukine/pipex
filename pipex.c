/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkaoukin <mkaoukin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/11 12:06:29 by mkaoukin          #+#    #+#             */
/*   Updated: 2024/06/12 12:23:08 by mkaoukin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

size_t	ft_strlen(const char *str, int flag)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	if (flag == 0)
	{
		while (str[i])
			i++;
	}
	else
	{
		while (str[i] && str[i] != '\n')
			i++;
	}
	return (i);
}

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

static void	command2(t_fd	*fd, char **av, char **env)
{
	char	**cmd2;

	parsing(av, env, fd, 3);
	close(fd->p[1]);
	dup2(fd->p[0], STDIN_FILENO);
	close(fd->p[0]);
	fd->file1 = open(av[4], O_RDWR | O_CREAT | O_TRUNC, 0777);
	if (fd->file1 < 0)
		ft_exit(1, av[4], "ERROR IN OUTFILE\n");
	cmd2 = ft_split(av[3], ' ');
	dup2(fd->file1, STDOUT_FILENO);
	close(fd->file1);
	if (execve(fd->path1, cmd2, env) == -1)
		ft_exit(1, av[3], " No such file or directory\n");
}

static void	command1(t_fd	*fd, char **av, char **env)
{
	char	**cmd1;

	parsing(av, env, fd, 2);
	close(fd->p[0]);
	fd->file = open(av[1], O_RDWR);
	if (fd->file < 0)
		ft_exit(1, av[1], "No such file or directory\n");
	dup2(fd->file, STDIN_FILENO);
	close(fd->file);
	dup2(fd->p[1], STDOUT_FILENO);
	close(fd->p[1]);
	cmd1 = ft_split(av[2], ' ');
	if (execve(fd->path1, cmd1, env) == -1)
		ft_exit(1, av[2], "command not found\n");
}

int	main(int ac, char **av, char **env)
{
	t_fd	fd;

	if (ac == 5)
	{
		if (pipe(fd.p) == -1)
			ft_exit(1, "pipe", "ERROR PIPE\n");
		fd.id1 = fork ();
		if (fd.id1 == -1)
			ft_exit(1, "error", "ERROR FORK()\n");
		if (fd.id1 == 0)
			command1(&fd, av, env);
		fd.id2 = fork ();
		if (fd.id2 == -1)
			ft_exit(1, "error", "ERROR FORK()\n");
		if (fd.id2 == 0)
			command2(&fd, av, env);
		close (fd.p[1]);
		close (fd.p[0]);
		wait(NULL);
		wait(NULL);
	}
	else
		write (2, "Error_Argc\n", 10);
}
