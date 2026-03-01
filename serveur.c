/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: massah <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 18:48:05 by massah            #+#    #+#             */
/*   Updated: 2026/01/14 18:52:38 by massah           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static t_server g_server;

void    handler(int sig, siginfo_t *info, void *context)
{
    (void)context;
    pid_t   client_pid;
    int bit;

    client_pid = info->si_pid;
    if (sig == SIGUSR1)
        bit = 0;
    else if (sig == SIGUSR2)
        bit = 1;
    g_server.value = g_server.value * 2 + bit;
    g_server.bit_count++;
    if (g_server.bit_count == 8)
    {
        if (g_server.value == '\0')
        {
            write(1, "\n", 1);
            kill(client_pid, SIGUSR1);
        }
        else
            write(1, &g_server.value, 1);
        g_server.value = 0;
        g_server.bit_count = 0;
    }
}

int main(void)
{
    struct  sigaction sa;
    pid_t   pid;

    pid = getpid();
    sa.sa_sigaction = &handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    ft_printf("Server PID: %d", pid);
    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);
    write(1, "\n", 1);
    while (1)
        pause();
    return (0);
}