/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 21:58:47 by mrazem            #+#    #+#             */
/*   Updated: 2025/07/18 00:26:32 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_header.h"

volatile sig_atomic_t	g_ack = 0;

void	handle_ack(int sig, siginfo_t *info, void *context)
{
	(void)context;
	(void) info;
	if (sig == SIGUSR2)
		g_ack = 1;
	else if (sig == SIGUSR1)
	{
		write(1, "My message recieved. Adios.\n", 29);
		exit(0);
	}
}

void	send_character(pid_t server_pid, char c)
{
	int	i;

	i = 8;
	while (i > 0)
	{
		i--;
		g_ack = 0;
		if (((c >> i) & 1) == 0)
		{
			// usleep(75);
			kill(server_pid, SIGUSR1);
		}
		else if (((c >> i) & 1) == 1)
		{
			// usleep(75);
			kill(server_pid, SIGUSR2);
		}
		// usleep(75);
		while (!g_ack)
			usleep(1);	
		//pause();
	}
}

int	check_pid(char *pid)
{
	pid_t	server_pid;
	int		i;

	i = 0;
	while (pid[i])
	{
		if (pid[i] < '0' || pid[i] > '9')
		{
			write(2, "Error: PID must be a positive number\n", 37);
			exit(1);
		}
		i++;
	}
	server_pid = ft_atoi(pid);
	if (server_pid <= 0 || kill(server_pid, 0) == -1)
	{
		write(2, "Invalid PID, wise-ass.\n", 23);
		exit(1);
	}
	return (server_pid);
}

int	main(int ac, char **av)
{
	pid_t				server_pid;
	struct sigaction	sa;

	if (ac != 3)
	{
		ft_printf("Get it together...\n./client <Server PID> \"String\"\n");
		return (1);
	}
	server_pid = check_pid(av[1]);
	sa.sa_sigaction = handle_ack;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR2, &sa, NULL);
	sigaction(SIGUSR1, &sa, NULL);
	while (*av[2])
	{
		send_character(server_pid, *av[2]);
		av[2]++;
	}
	send_character(server_pid, '\0');
	return (0);
}
