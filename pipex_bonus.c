/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkaoukin <mkaoukin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/15 14:10:39 by mkaoukin          #+#    #+#             */
/*   Updated: 2024/06/12 12:52:46 by mkaoukin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static void	command1(t_fd	*fd, char **av, char **env, int i)
{
	char	**cmd1;
	int		p[2];

	parsing_b(av, env, fd, i);
	if (pipe(p) == -1)
		ft_exit(1, "pipe", "ERROR PIPE\n");
	fd->id1 = fork();
	if (fd->id1 == -1)
		ft_exit(1, "error", "ERROR FORK()\n");
	if (fd->id1 == 0)
	{
		close(p[0]);
		cmd1 = ft_split(av[i], ' ');
		dup2(p[1], STDOUT_FILENO);
		close(p[1]);
		if (execve(fd->path1, cmd1, env) == -1)
			ft_exit(1, av[i], "command not found\n");
	}
	else
	{
		close(p[1]);
		dup2(p[0], STDIN_FILENO);
		close(p[0]);
	}
}

static void	here_d(char *av, t_fd *fd)
{
	char	*line;

	fd->id2 = open ("/tmp/here_doc", O_CREAT | O_RDWR | O_APPEND, 0777);
	while (1)
	{
		line = get_next_line(STDIN_FILENO);
		if (!line)
			exit(1);
		if ((ft_strlen(line, 1) == ft_strlen(av, 0))
			&& (ft_strncmp(line, av, ft_strlen(line, 1)) == 0))
		{
			free(line);
			break ;
		}
		write (fd->id2, line, ft_strlen(line, 0));
		free (line);
		line = NULL;
	}
	close (fd->id2);
	fd->id2 = open ("/tmp/here_doc", O_RDWR | O_APPEND, 0777);
	if (fd->id2 == -1)
		ft_exit(1, "error", "file herc\n");
	dup2(fd->id2, STDIN_FILENO);
	close (fd->id2);
}

static void	ft_function1(int ac, char **av, char **env, t_fd *fd)
{
	if (ft_strcmp(av[1], "here_doc") == 0)
	{
		if (ac != 6)
			ft_exit(1, "error", "Error_Argc\n");
		here_d(av[2], fd);
		fd->i = 2;
	}
	else
	{
		fd->file = open(av[1], O_RDWR);
		if (fd->file == -1)
			ft_exit(1, av[1], "No such file or directory\n");
		dup2(fd->file, STDIN_FILENO);
		close (fd->file);
		fd->i = 1;
	}
	while (++fd->i < ac - 2)
	{
		command1(fd, av, env, fd->i);
		if (fd->path1)
		{
			free(fd->path1);
			fd->path1 = NULL;
		}
	}
}

int	main(int ac, char **av, char **env)
{
	t_fd	fd;

	if (ac >= 5)
	{
		ft_function1(ac, av, env, &fd);
		free (fd.path1);
		unlink("/tmp/here_doc");
		command3(&fd, av, env, fd.i);
		close(0);
		while (wait(NULL) != -1)
			;
	}
	else
		write (2, "Error_Argc\n", 11);
}
