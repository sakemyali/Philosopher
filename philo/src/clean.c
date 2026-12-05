/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:01:46 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:01:46 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

void	clean_table(t_table *table, long forks, long philos)
{
	long	i;

	i = -1;
	while (++i < forks)
		ft_mutex(&table->forks[i].fork, DESTROY);
	i = -1;
	while (++i < philos)
		ft_mutex(&table->philos[i].philo_mutex, DESTROY);
	ft_mutex(&table->write_mutex, DESTROY);
	ft_mutex(&table->table_mutex, DESTROY);
	free(table->philos);
	free(table->forks);
}
