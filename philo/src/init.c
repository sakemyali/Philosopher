/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 16:07:21 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/05 23:31:56 by mosakura         ###   ########.fr       */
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
	long		i;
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
		if (ft_mutex(&philo->philo_mutex, INIT))
			return (1);
	}
	return (0);
}

int	data_init(t_table *table)
{
	long	i;

	i = -1;
	table->end_simulation = false;
	table->all_threads_ready = false;
	table->philos = (t_philo *)malloc(sizeof(t_philo) * table->philo_n);
	table->forks = (t_fork *)malloc(sizeof(t_fork) * table->philo_n);
	if (!table->philos || !table->forks)
		return (error_message("Memory allocation failed.\n"));
	if (ft_mutex(&table->table_mutex, INIT)
		|| ft_mutex(&table->write_mutex, INIT))
		return (1);
	while (++i < table->philo_n)
	{
		if (ft_mutex(&table->forks[i].fork, INIT))
			return (1);
		table->forks[i].fork_id = i;
	}
	return (philo_init(table));
}
