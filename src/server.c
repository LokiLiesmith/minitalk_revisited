/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 21:58:57 by mrazem            #+#    #+#             */
/*   Updated: 2025/07/18 00:26:31 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_header.h"

void	final_ack(pid_t *current_pid)
{
	write(1, "\n", 1);
	kill(*current_pid, SIGUSR1);
}

void	handle_signal(int sig, siginfo_t *info, void *context)
{
	static int				bit_i = 0;
	static unsigned char	current_char = 0;
	static pid_t			current_pid = 0;

	if (info->si_pid != current_pid && info->si_pid)
	{
		current_pid = info->si_pid;
		bit_i = 0;
		current_char = 0;
	}
	(void)context;
	if (sig == SIGUSR2)
		current_char |= (1 << (7 - bit_i));
	if (++bit_i == 8)
	{
		if (current_char == '\0')
		{
			final_ack(&current_pid);
			return ;
		}
		write(1, &current_char, 1);
		current_char = 0;
		bit_i = 0;
	}
	kill(current_pid, SIGUSR2);
}

int	main(void)
{
	pid_t				pid;
	struct sigaction	sa;

	pid = getpid();
	sa.sa_sigaction = handle_signal;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	ft_printf("Call me: %d\n", pid);
	while (420)
	{
		pause();
	}
	return (0);
}

// void	handle_signal(int sig, siginfo_t *info, void *context)
// {
// 	static int				bit_i = 0;
// 	static unsigned char	current_char = 0;
// 	static pid_t			current_pid = 0;

// 	if (info->si_pid != current_pid)
// 	{
// 		current_pid = info->si_pid;
// 		bit_i = 0;
// 		current_char = 0;
// 	}
// 	(void)context;
// 	if (sig == SIGUSR2)
// 		current_char |= (1 << (7 - bit_i));
// 	bit_i++;
// 	if (bit_i == 8)
// 	{
// 		if (current_char == '\0')
// 		{
// 			write(1, "\n", 1);
// 			kill(info->si_pid, SIGUSR1);
// 			return ;
// 		}
// 		else
// 			write(1, &current_char, 1);
// 		current_char = 0;
// 		bit_i = 0;
// 	}
// 	if (sig == SIGUSR1 || sig == SIGUSR2)
// 		kill(info->si_pid, SIGUSR2);
// }