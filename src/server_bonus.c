/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ejones <ejones.42angouleme@gmail.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 21:37:29 by ejones            #+#    #+#             */
/*   Updated: 2026/02/21 17:07:09 by ejones           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/minitalk.h"

static volatile sig_atomic_t	g_bit = 0;

static void	handler(int signum, siginfo_t *info, void *content)
{
	static int	n = 0;
	static int	bits = 0;

	(void)content;
	if (signum == SIGUSR1)
		g_bit = 1;
	else
		g_bit = 0;

	if (g_bit == 0 && bits < 8)
		n ++;
	else
		n = 0;
	bits ++;

	if (bits >= 8 && n >= 8)
	{
		kill(info->si_pid, SIGUSR1);
		n = 0;
	}
	if (bits == 8)
		bits = 0;
	kill(info->si_pid, SIGUSR2);
}

char	get_char(char c)
{
	c <<= 1;
	if (g_bit == 1)
		c |= 1;
	return (c);
}

static char	*ft_strjoin_m(char *s1, char const *s2)
{
	char	*s3;
	size_t	len1;
	size_t	lenx;

	if (!s2)
		return (NULL);
	len1 = ft_strlen(s1);
	lenx = (len1 + ft_strlen(s2));
	s3 = (char *)ft_calloc((lenx + 1), sizeof(char));
	if (!s3)
		return (NULL);
	if (s1)
	{
		ft_strlcpy(s3, s1, (len1 + 1));
		free(s1);
	}
	ft_strlcpy(&s3[len1], s2, ft_strlen(s2) + 1);
	return (s3);
}

void	getstr(void)
{
	static char	c = 0;
	static char	*str = 0;
	static int	bits = 0;

	c = get_char(c);
	bits++;
	if (bits >= 8)
	{
		str = ft_strjoin_m(str, &c);
		if (c == '\0')
		{
			ft_printf("%s\n", str);
			free(str);
			str = NULL;
		}
		bits = 0;
		c = 0;
	}
}

int	main(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = &handler;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	ft_printf("PID : %d\n", getpid());
	ft_printf("waiting for message\n");
	while (1)
	{
		pause();
		getstr();
	}
	return (0);
}
