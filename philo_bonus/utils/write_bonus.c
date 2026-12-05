/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:58:12 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:58:12 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

static int	put_number(char *buf, long n)
{
	char	digits[20];
	int		len;
	int		i;

	len = 0;
	while (n > 0 || len == 0)
	{
		digits[len] = n % 10 + '0';
		len++;
		n /= 10;
	}
	i = -1;
	while (++i < len)
		buf[i] = digits[len - 1 - i];
	return (len);
}

static void	put_status(long elapsed, int id, char *msg)
{
	char	line[64];
	int		len;

	len = put_number(line, elapsed);
	line[len] = ' ';
	len++;
	len += put_number(line + len, id);
	line[len] = ' ';
	len++;
	while (*msg)
	{
		line[len] = *msg;
		len++;
		msg++;
	}
	line[len] = '\n';
	len++;
	write(1, line, len);
}

void	write_philo_status(t_philo_status status, t_philo *philo)
{
	long	elapsed;

	ft_sem(philo->table->write_sem, WAIT);
	elapsed = get_time(MILLISECOND) - philo->table->start_simulation;
	if (status == TAKE_FIRST_FORK || status == TAKE_SECOND_FORK)
		put_status(elapsed, philo->id, "has taken a fork");
	else if (status == EATING)
		put_status(elapsed, philo->id, "is eating");
	else if (status == SLEEPING)
		put_status(elapsed, philo->id, "is sleeping");
	else if (status == THINKING)
		put_status(elapsed, philo->id, "is thinking");
	else if (status == DIED)
		put_status(elapsed, philo->id, "died");
	if (status != DIED)
		ft_sem(philo->table->write_sem, POST);
}
