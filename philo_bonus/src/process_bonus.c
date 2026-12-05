/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:58:12 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 01:25:11 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

static void	meal_sem_name(char *name, int id)
{
	const char	*prefix;
	int			len;
	int			div;

	prefix = SEM_MEAL;
	len = 0;
	while (prefix[len])
	{
		name[len] = prefix[len];
		len++;
	}
	div = 1;
	while (id / div >= 10)
		div *= 10;
	while (div > 0)
	{
		name[len] = id / div % 10 + '0';
		len++;
		div /= 10;
	}
	name[len] = '\0';
}

static void	philo_exit(t_table *table, int status)
{
	if (table->philo.meal_sem)
		ft_sem(table->philo.meal_sem, CLOSE);
	clean_table(table);
	exit(status);
}

static void	dine(t_philo *philo)
{
	de_synchronize_philos(philo);
	while (1)
	{
		eat(philo);
		if (philo->full)
			break ;
		write_philo_status(SLEEPING, philo);
		ft_usleep(philo->table->time_to_sleep);
		thinking(philo, false);
	}
}

void	philo_process(t_table *table, int id)
{
	t_philo	*philo;
	char	name[32];

	philo = &table->philo;
	philo->id = id;
	philo->meals_counter = 0;
	philo->full = false;
	philo->table = table;
	meal_sem_name(name, id);
	philo->meal_sem = open_sem(name, 1);
	if (!philo->meal_sem)
		philo_exit(table, 2);
	while (get_time(MILLISECOND) < table->start_simulation)
		usleep(100);
	philo->last_meal_time = table->start_simulation;
	if (start_monitor(philo))
		philo_exit(table, 2);
	dine(philo);
	pthread_join(philo->monitor, NULL);
	philo_exit(table, 0);
}
