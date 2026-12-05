/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 01:02:05 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 01:30:09 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

static void	*monitor_philo(void *data)
{
	t_philo	*philo;
	long	elapsed;
	bool	full;

	philo = (t_philo *)data;
	while (1)
	{
		ft_sem(philo->meal_sem, WAIT);
		full = philo->full;
		elapsed = get_time(MILLISECOND) - philo->last_meal_time;
		ft_sem(philo->meal_sem, POST);
		if (full)
			return (NULL);
		if (elapsed > philo->table->time_to_die / 1e3)
		{
			write_philo_status(DIED, philo);
			free(philo->table->pids);
			exit(1);
		}
		usleep(500);
	}
	return (NULL);
}

int	start_monitor(t_philo *philo)
{
	if (pthread_create(&philo->monitor, NULL, monitor_philo, philo))
		return (error_message("pthread_create failed.\n"));
	return (0);
}
