/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:53:47 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:53:47 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

void	clean_table(t_table *table)
{
	if (table->forks)
		ft_sem(table->forks, CLOSE);
	if (table->write_sem)
		ft_sem(table->write_sem, CLOSE);
	if (table->take_sem)
		ft_sem(table->take_sem, CLOSE);
	free(table->pids);
}
