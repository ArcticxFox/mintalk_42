/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 21:37:11 by ejones            #+#    #+#             */
/*   Updated: 2026/02/24 19:50:02 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

int	g_ack = 0;

void	handler(int signum)
{
	g_ack = 1;
	if (signum == SIGUSR1)
	{
		usleep(250000);
		write(1, "\n#======== message was received ✉️  ========#\n", 50);
		exit(0);
	}
}

void	send_message(char *str, pid_t pid)
{
	int	i;
	int	n;
	int	len;

	i = 0;
	len = ft_strlen(str);
	while (i <= len)
	{
		n = 0;
		while (n < 8)
		{
			g_ack = 0;
			if ((str[i] >> (7 - n)) & 1)
				kill(pid, SIGUSR1);
			else
				kill(pid, SIGUSR2);
			n++;
			while (!g_ack)
				pause();
			usleep(400);
		}
		i++;
	}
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
	struct sigaction	sa;

	ft_bzero(&sa, sizeof(sa));
	sa.sa_handler = &handler;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	if (ac != 3 || check_pid(av[1]) == -2)
	{
		write(2, "Format : ./client <pid of server> <message>\n", 49);
		return (0);
	}
	pid = ft_atoi(av[1]);
	send_message(av[2], pid);
	exit(0);
}
