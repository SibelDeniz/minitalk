#include "minitalk.h"

static void	reset_state(unsigned char *c, int *bit, pid_t *client_pid, pid_t new_pid)
{
	*c = 0;
	*bit = 0;
	*client_pid = new_pid;
}

static void	sig_handler(int sig, siginfo_t *info, void *context)
{
	static unsigned char	c;
	static int				bit;
	static pid_t			client_pid;

	(void)context;
	if (!info || info->si_pid <= 0)
		return ;
	if (client_pid != info->si_pid)
		reset_state(&c, &bit, &client_pid, info->si_pid);
	if (sig == SIGUSR2)
		c |= (1 << bit);
	bit++;
	if (bit == 8)
	{
		if (c == '\0')
		{
			write(1, "\n", 1);
			kill(info->si_pid, SIGUSR2);
			client_pid = 0;
		}
		else
			write(1, &c, 1);
		c = 0;
		bit = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

static int	setup_signals(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = sig_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO | SA_RESTART;
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		return (-1);
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		return (-1);
	return (0);
}

int	main(void)
{
	pid_t	pid;

	pid = getpid();
	ft_putstr_fd("Server PID: ", 1);
	ft_putnbr_fd((int)pid, 1);
	write(1, "\n", 1);
	if (setup_signals() == -1)
		return (ft_putstr_fd("Error: signal setup failed.\n", 2), 1);
	while (1)
		pause();
	return (0);
}
