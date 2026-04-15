#include "minitalk.h"

static volatile sig_atomic_t	g_state = 0;

static void	sig_handler(int sig)
{
	if (sig == SIGUSR1)
		g_state |= STATE_ACK;
	else if (sig == SIGUSR2)
		g_state |= STATE_DONE;
}

static int	setup_signals(void)
{
	struct sigaction	sa;

	sa.sa_handler = sig_handler;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	sa.sa_flags = SA_RESTART;
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		return (-1);
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		return (-1);
	return (0);
}

static int	send_byte(pid_t server_pid, unsigned char c)
{
	int	bit;
	int	sig;

	bit = 0;
	while (bit < 8)
	{
		g_state &= ~STATE_ACK;
		sig = SIGUSR1;
		if ((c >> bit) & 1)
			sig = SIGUSR2;
		if (kill(server_pid, sig) == -1)
			return (-1);
		while (!(g_state & STATE_ACK))
			pause();
		bit++;
	}
	return (0);
}

static int	send_message(pid_t server_pid, const char *msg)
{
	size_t	i;

	i = 0;
	while (1)
	{
		if (send_byte(server_pid, (unsigned char)msg[i]) == -1)
			return (-1);
		if (msg[i] == '\0')
			break ;
		i++;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	pid_t	server_pid;

	if (argc != 3)
		return (ft_putstr_fd("Usage: ./client <server_pid> <message>\n", 2), 1);
	if (!ft_parse_pid(argv[1], &server_pid))
		return (ft_putstr_fd("Error: invalid server PID.\n", 2), 1);
	if (setup_signals() == -1)
		return (ft_putstr_fd("Error: signal setup failed.\n", 2), 1);
	if (send_message(server_pid, argv[2]) == -1)
		return (ft_putstr_fd("Error: failed to send message.\n", 2), 1);
	while (!(g_state & STATE_DONE))
		pause();
	return (0);
}
