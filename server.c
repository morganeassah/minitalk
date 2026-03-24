/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   serveur.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: massah <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 18:48:05 by massah            #+#    #+#             */
/*   Updated: 2026/02/20 18:52:38 by massah           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static t_server	g_server;

void	handler(int sig, siginfo_t *info, void *context)
{
	(void)context;
	int		bit;
	pid_t	client_pid;

	bit = 0;
	client_pid = info->si_pid;
	if (sig == SIGUSR1)
		bit = 0;
	else if (sig == SIGUSR2)
		bit = 1;
	g_server.value = g_server.value * 2 + bit;
	g_server.bit_count++;
	kill(client_pid, SIGUSR2);
	if (g_server.bit_count == 8)
	{
		if (g_server.value == '\0')
			write(1, "\n", 1);
		else
			write(1, &g_server.value, 1);
		g_server.value = 0;
		g_server.bit_count = 0;
	}
}

int	main(void)
{
	struct sigaction	sa;
	pid_t				pid;

	pid = getpid();
	sa.sa_sigaction = &handler;
	sa.sa_flags = SA_SIGINFO | SA_RESTART | SA_NODEFER;
	sigemptyset(&sa.sa_mask);
	ft_printf("Server PID: %d", pid);
	sigaddset(&sa.sa_mask, SIGUSR1);    // ← bloque SIGUSR1 pendant le handler
    sigaddset(&sa.sa_mask, SIGUSR2);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	write(1, "\n", 1);
	while (1)
		pause();
	return (0);
}
