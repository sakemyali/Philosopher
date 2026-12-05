/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:58:12 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:58:12 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

void	philo_process(t_table *table, int id)
{
	t_philo	*philo;

	philo = &table->philo;
	philo->id = id;
	philo->meals_counter = 0;
	philo->full = false;
	philo->table = table;
	while (get_time(MILLISECOND) < table->start_simulation)
		usleep(100);
	philo->last_meal_time = table->start_simulation;
	while (1)
	{
		eat(philo);
		if (philo->full)
			break ;
		write_philo_status(SLEEPING, philo);
		ft_usleep(table->time_to_sleep);
		write_philo_status(THINKING, philo);
	}
	clean_table(table);
	exit(0);
}
