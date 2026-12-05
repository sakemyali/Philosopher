/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:53:47 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 01:02:05 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

int	data_init(t_table *table)
{
	table->philo.meal_sem = NULL;
	table->forks = open_sem(SEM_FORKS, table->philo_n);
	table->write_sem = open_sem(SEM_WRITE, 1);
	table->take_sem = open_sem(SEM_TAKE, 1);
	table->pids = (pid_t *)malloc(sizeof(pid_t) * table->philo_n);
	if (!table->pids)
		error_message("Memory allocation failed.\n");
	if (!table->forks || !table->write_sem || !table->take_sem
		|| !table->pids)
	{
		clean_table(table);
		return (1);
	}
	memset(table->pids, 0, sizeof(pid_t) * table->philo_n);
	return (0);
}
