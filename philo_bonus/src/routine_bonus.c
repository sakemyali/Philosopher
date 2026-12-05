/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:58:12 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:58:12 by mosakura         ###   ########.fr       */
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
	philo->last_meal_time = get_time(MILLISECOND);
	philo->meals_counter++;
	write_philo_status(EATING, philo);
	ft_usleep(philo->table->time_to_eat);
	ft_sem(philo->table->forks, POST);
	ft_sem(philo->table->forks, POST);
	if (philo->table->n_limit_meals > 0
		&& philo->meals_counter == philo->table->n_limit_meals)
		philo->full = true;
}
