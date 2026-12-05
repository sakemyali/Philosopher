/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 16:07:21 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:01:46 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdlib.h>

static void	assign_fork(t_philo *philo, t_fork *forks, int position)
{
	int	philo_n;

	philo_n = philo->table->philo_n;
	if (philo->id % 2 != 0)
	{
		philo->fork1 = &forks[(position + 1) % philo_n];
		philo->fork2 = &forks[position];
	}
	else if ((philo->id % 2) == 0)
	{
		philo->fork1 = &forks[position];
		philo->fork2 = &forks[(position + 1) % philo_n];
	}

}

static int	philo_init(t_table *table)
{
	long	i;
	t_philo	*philo;

	i = -1;
	while (++i < table->philo_n)
	{
		philo = table->philos + i;
		philo->id = i + 1;
		philo->full = false;
		philo->meals_counter = 0;
		philo->table = table;
		assign_fork(philo, table->forks, i);
		table->forks[i].fork_id = i;
		if (ft_mutex(&table->forks[i].fork, INIT))
		{
			clean_table(table, i, i);
			return (1);
		}
		if (ft_mutex(&philo->philo_mutex, INIT))
		{
			clean_table(table, i + 1, i);
			return (1);
		}
	}
	return (0);
}

int	data_init(t_table *table)
{
	table->end_simulation = false;
	table->all_threads_ready = false;
	if (ft_mutex(&table->table_mutex, INIT))
		return (1);
	if (ft_mutex(&table->write_mutex, INIT))
	{
		ft_mutex(&table->table_mutex, DESTROY);
		return (1);
	}
	table->philos = (t_philo *)malloc(sizeof(t_philo) * table->philo_n);
	table->forks = (t_fork *)malloc(sizeof(t_fork) * table->philo_n);
	if (!table->philos || !table->forks)
	{
		clean_table(table, 0, 0);
		return (error_message("Memory allocation failed.\n"));
	}
	return (philo_init(table));
}
