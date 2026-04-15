#ifndef MINITALK_H
# define MINITALK_H

# include <limits.h>
# include <signal.h>
# include <stddef.h>
# include <unistd.h>

# define STATE_ACK 1
# define STATE_DONE 2

int		ft_putstr_fd(const char *s, int fd);
void	ft_putnbr_fd(int n, int fd);
int		ft_parse_pid(const char *s, pid_t *pid);

#endif
