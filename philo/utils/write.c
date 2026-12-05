/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 17:35:50 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/05 23:16:10 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

static void	write_normal(t_philo_status status, t_philo *philo, long elapsed)
{
	if (status == TAKE_FIRST_FORK || status == TAKE_SECOND_FORK)
		printf("%ld %d has taken a fork\n", elapsed, philo->id);
	else if (status == EATING)
		printf("%ld %d is eating\n", elapsed, philo->id);
	else if (status == SLEEPING)
		printf("%ld %d is sleeping\n", elapsed, philo->id);
	else if (status == THINKING)
		printf("%ld %d is thinking\n", elapsed, philo->id);
	else if (status == DIED)
		printf("%ld %d died\n", elapsed, philo->id);
}

static void	write_debug(t_philo_status status, t_philo *philo, long elapsed)
{
	if (status == TAKE_FIRST_FORK)
		printf(BWHT"%-6ld"RST" %d has taken the 1st fork "BBLU"[%d]\n"RST,
			elapsed, philo->id, philo->fork1->fork_id);
	else if (status == TAKE_SECOND_FORK)
		printf(BWHT"%-6ld"RST" %d has taken the 2nd fork "BBLU"[%d]\n"RST,
			elapsed, philo->id, philo->fork2->fork_id);
	else if (status == EATING)
		printf(BWHT"%-6ld"BCYN" %d is eating "BYEL"[%ld]\n"RST,
			elapsed, philo->id, philo->meals_counter);
	else if (status == SLEEPING)
		printf(BWHT"%-6ld"RST" %d is sleeping\n", elapsed, philo->id);
	else if (status == THINKING)
		printf(BWHT"%-6ld"RST" %d is thinking\n", elapsed, philo->id);
	else if (status == DIED)
		printf(BRED"%-6ld %d died\n"RST, elapsed, philo->id);
}

void	write_philo_status(t_philo_status status, t_philo *philo, bool debug)
{
	long	elapsed;

	ft_mutex(&philo->table->write_mutex, LOCK);
	if (!simulation_end(philo->table))
	{
		elapsed = get_time(MILLISECOND) - philo->table->start_simulation;
		if (status == DIED)
			set_bool(&philo->table->table_mutex,
				&philo->table->end_simulation, true);
		if (debug)
			write_debug(status, philo, elapsed);
		else
			write_normal(status, philo, elapsed);
	}
	ft_mutex(&philo->table->write_mutex, UNLOCK);
}
