/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:58:12 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 02:40:36 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

void	eat(t_philo *philo)
{
	ft_sem(philo->table->take_sem, WAIT);
	ft_sem(philo->table->forks, WAIT);
	write_philo_status(TAKE_FIRST_FORK, philo);
	ft_sem(philo->table->forks, WAIT);
	write_philo_status(TAKE_SECOND_FORK, philo);
	ft_sem(philo->table->take_sem, POST);
	ft_sem(philo->meal_sem, WAIT);
	philo->last_meal_time = get_time(MILLISECOND);
	ft_sem(philo->meal_sem, POST);
	philo->meals_counter++;
	write_philo_status(EATING, philo);
	ft_usleep(philo->table->time_to_eat);
	ft_sem(philo->table->forks, POST);
	ft_sem(philo->table->forks, POST);
	if (philo->table->n_limit_meals > 0
		&& philo->meals_counter == philo->table->n_limit_meals)
	{
		ft_sem(philo->meal_sem, WAIT);
		philo->full = true;
		ft_sem(philo->meal_sem, POST);
	}
}

void	thinking(t_philo *philo, bool pre_simulation)
{
	long	t_eat;
	long	t_sleep;
	long	t_think;

	if (!pre_simulation)
		write_philo_status(THINKING, philo);
	if (philo->table->philo_n % 2 == 0)
		return ;
	t_eat = philo->table->time_to_eat;
	t_sleep = philo->table->time_to_sleep;
	t_think = t_eat * 2 - t_sleep;
	if (t_think < 0)
		t_think = 0;
	ft_usleep(t_think * 0.42);
}

void	de_synchronize_philos(t_philo *philo)
{
	if (philo->table->philo_n % 2 == 0)
	{
		if (philo->id % 2 == 0)
			ft_usleep(philo->table->time_to_eat / 2);
	}
	else if (philo->table->philo_n > 1)
	{
		if (philo->id % 2)
			thinking(philo, true);
	}
}
