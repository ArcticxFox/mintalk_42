/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 17:12:42 by ejones            #+#    #+#             */
/*   Updated: 2026/02/14 19:45:32 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile sig_atomic_t	g_ack = 0;

void	handler(int signum)
{
	(void)signum;
	g_ack = 1;
}

void	send_bits(char chr, pid_t pid)
{
	int	n;

	n = 0;
	while (n < 8)
	{
		g_ack = 0;
		if ((chr >> (7 - n)) & 1)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		n++;
		while (!g_ack)
			pause();
		usleep(10);
	}
}

void	send_message(char *str, pid_t pid)
{
	int	i;

	i = 0;
	while (str[i])
	{
		send_bits(str[i], pid);
		i++;
	}
	send_bits('\n', pid);
	send_bits(0, pid);
}

int	check_pid(char *pid)
{
	int	i;

	i = 0;
	while (pid[i])
	{
		if (!ft_isdigit(pid[i]))
			return (-2);
		i++;
	}
	return (1);
}

int	main(int ac, char **av)
{
	pid_t				pid;
	int					test;
	struct sigaction	sa;

	ft_bzero(&sa, sizeof(sa));
	sa.sa_handler = &handler;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR2, &sa, NULL);
	test = 1;
	if (ac != 3 || check_pid(av[1]) == -2)
	{
		write(2, "Format : ./client < pid of server > < message >\n", 49);
		return (0);
	}
	pid = ft_atoi(av[1]);
	send_message(av[2], pid);
	exit(0);
}
