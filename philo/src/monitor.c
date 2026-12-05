/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:40:06 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/05 23:40:06 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

static bool	philo_died(t_philo *philo)
{
	bool	died;
	long	elapsed;

	ft_mutex(&philo->philo_mutex, LOCK);
	elapsed = get_time(MILLISECOND) - philo->last_meal_time;
	died = !philo->full && elapsed > philo->table->time_to_die / 1e3;
	ft_mutex(&philo->philo_mutex, UNLOCK);
	return (died);
}

void	monitor_dinner(t_table *table)
{
	long	i;
	bool	all_full;

	while (!simulation_end(table))
	{
		i = -1;
		all_full = true;
		while (++i < table->philo_n && !simulation_end(table))
		{
			if (philo_died(table->philos + i))
				write_philo_status(DIED, table->philos + i, DEBUG_MODE);
			else if (!get_bool(&table->philos[i].philo_mutex,
					&table->philos[i].full))
				all_full = false;
		}
		if (all_full)
			set_bool(&table->table_mutex, &table->end_simulation, true);
		usleep(500);
	}
}
