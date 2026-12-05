/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 21:43:53 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/05 23:35:56 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	spin_lock(philo->table);
	while (!simulation_end(philo->table))
	{
		eat(philo);
		if (philo->full)
			break ;
		write_philo_status(SLEEPING, philo, DEBUG_MODE);
		ft_usleep(philo->table->time_to_sleep, philo->table);
		write_philo_status(THINKING, philo, DEBUG_MODE);
	}
	return (NULL);
}

static int	join_philos(t_table *table, long created)
{
	long	i;
	int		status;

	i = -1;
	status = 0;
	while (++i < created)
	{
		if (ft_thread(&table->philos[i].thread_id, NULL, NULL, JOIN))
			status = 1;
	}
	return (status);
}

static int	create_philos(t_table *table, void *(*routine)(void *))
{
	long	i;

	i = -1;
	while (++i < table->philo_n)
	{
		if (ft_thread(&table->philos[i].thread_id, routine,
				&table->philos[i], CREATE))
		{
			set_bool(&table->table_mutex, &table->end_simulation, true);
			set_bool(&table->table_mutex, &table->all_threads_ready, true);
			join_philos(table, i);
			return (1);
		}
	}
	return (0);
}

int	start_dinner(t_table *table)
{
	long	i;

	if (table->n_limit_meals == 0)
		return (0);
	else if (table->philo_n == 1)
	{
		if (create_philos(table, simulation))
			return (1);
	}
	else if (create_philos(table, simulation))
		return (1);
	table->start_simulation = get_time(MILLISECOND);
	i = -1;
	while (++i < table->philo_n)
		table->philos[i].last_meal_time = table->start_simulation;
	set_bool(&table->table_mutex, &table->all_threads_ready, true);
	monitor_dinner(table);
	return (join_philos(table, table->philo_n));
}
