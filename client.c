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

void    handler(int sig)
{
    if (sig == SIGUSR1)
        write(1, "Message reçu\n", 14);
}

void    send_message(char *str, int pid)
{
    int size;
    int i;
    int j;
    char    c;

    i = 0;
    size = ft_strlen(str);
    while (i <= size)
    {
        c = str[i];
        j = 7;
        while (j >= 0)
        {
            if ((c >> j) & 1)
                kill(pid, SIGUSR2);
            else
                kill(pid, SIGUSR1);
            usleep(200);
            j--;
        }
        i++;
    }
}

pid_t return_pid(char *str)
{
    pid_t pid;
    int i;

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
    return (pid);
}

int main(int ac, char **av)
{
    if (ac != 3)
    {
        ft_printf("Wrong number of arguments.\n");
        exit(1);
    }
    signal(SIGUSR1, handler);
    send_message(av[2], return_pid(av[1]));
    return (0);
}