#include "minitalk.h"

int	ft_putstr_fd(const char *s, int fd)
{
	size_t	i;

	if (!s)
		return (-1);
	i = 0;
	while (s[i])
	{
		if (write(fd, &s[i], 1) < 0)
			return (-1);
		i++;
	}
	return (0);
}

void	ft_putnbr_fd(int n, int fd)
{
	long	nb;
	char	c;

	nb = n;
	if (nb < 0)
	{
		write(fd, "-", 1);
		nb = -nb;
	}
	if (nb >= 10)
		ft_putnbr_fd((int)(nb / 10), fd);
	c = (char)((nb % 10) + '0');
	write(fd, &c, 1);
}

static int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

int	ft_parse_pid(const char *s, pid_t *pid)
{
	long	value;

	if (!s || !*s)
		return (0);
	value = 0;
	while (*s)
	{
		if (!is_digit(*s))
			return (0);
		value = (value * 10) + (*s - '0');
		if (value > INT_MAX)
			return (0);
		s++;
	}
	if (value <= 0)
		return (0);
	*pid = (pid_t)value;
	return (1);
}
