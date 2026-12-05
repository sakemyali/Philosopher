/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:31:56 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/05 23:31:56 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

void	eat(t_philo *philo)
{
	ft_mutex(&philo->fork1->fork, LOCK);
	write_philo_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	ft_mutex(&philo->fork2->fork, LOCK);
	write_philo_status(TAKE_SECOND_FORK, philo, DEBUG_MODE);
	set_long(&philo->philo_mutex, &philo->last_meal_time,
		get_time(MILLISECOND));
	philo->meals_counter++;
	write_philo_status(EATING, philo, DEBUG_MODE);
	ft_usleep(philo->table->time_to_eat, philo->table);
	if (philo->table->n_limit_meals > 0
		&& philo->meals_counter == philo->table->n_limit_meals)
		set_bool(&philo->philo_mutex, &philo->full, true);
	ft_mutex(&philo->fork1->fork, UNLOCK);
	ft_mutex(&philo->fork2->fork, UNLOCK);
}
