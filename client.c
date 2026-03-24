/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: massah <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 18:48:05 by massah            #+#    #+#             */
/*   Updated: 2026/02/20 18:52:38 by massah           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static	sig_atomic_t	g_ack;

void	handler(int sig)
{
	if (sig == SIGUSR2)
	{
		g_ack = 1;
	}
}

void    send_bit(int pid, int bit)
{
    g_ack = 0;
    if (bit)
        kill(pid, SIGUSR2);
    else
        kill(pid, SIGUSR1);
    while (!g_ack)
        pause();
}

void	send_message(char *str, int pid)
{
	int		i;
	int		j;

	i = 0;
	while (str[i])
	{
		j = 7;
		while (j >= 0)
		{
			send_bit(pid, (str[i] >> j) & 1);
			j--;
		}
		i++;
	}
	j = 7;
	while (j >= 0)
	{
		send_bit(pid, 0);
		j--;
	}
}

pid_t	return_pid(char *str)
{
	pid_t	pid;
	int		i;

	i = 0;
	pid = 0;
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
			pid = pid * 10 + str[i] - '0';
		else
		{
			ft_printf("Wrong PID\n");
			exit(1);
		}
		i++;
	}
	if (kill(pid, 0) == - 1 || pid == 0)
	{
		ft_printf("PID does not exist\n");
		exit(1);
	}
	return (pid);
}

int	main(int ac, char **av)
{
	struct sigaction	sa;
	if (ac != 3)
	{
		ft_printf("Wrong number of arguments.\n");
		exit(1);
	}
    sa.sa_handler = handler;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR2, &sa, NULL);
	send_message(av[2], return_pid(av[1]));
	return (0);
}
