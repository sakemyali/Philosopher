/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:31:56 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/05 23:57:11 by mosakura         ###   ########.fr       */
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

void	thinking(t_philo *philo, bool pre_simulation)
{
	long	t_eat;
	long	t_sleep;
	long	t_think;

	if (!pre_simulation)
		write_philo_status(THINKING, philo, DEBUG_MODE);
	if (philo->table->philo_n % 2 == 0)
		return ;
	t_eat = philo->table->time_to_eat;
	t_sleep = philo->table->time_to_sleep;
	t_think = t_eat * 2 - t_sleep;
	if (t_think < 0)
		t_think = 0;
	ft_usleep(t_think * 0.42, philo->table);
}

void	de_synchronize_philos(t_philo *philo)
{
	if (philo->table->philo_n % 2 == 0)
	{
		if (philo->id % 2 == 0)
			ft_usleep(philo->table->time_to_eat / 2, philo->table);
	}
	else
	{
		if (philo->id % 2)
			thinking(philo, true);
	}
}
