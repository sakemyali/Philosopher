/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:58:12 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:58:12 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

static void	kill_philos(t_table *table)
{
	long	i;

	i = -1;
	while (++i < table->philo_n)
	{
		if (table->pids[i] > 0)
			kill(table->pids[i], SIGKILL);
	}
}

static void	forget_pid(t_table *table, pid_t pid)
{
	long	i;

	i = -1;
	while (++i < table->philo_n)
	{
		if (table->pids[i] == pid)
			table->pids[i] = 0;
	}
}

static int	wait_philos(t_table *table, long running)
{
	pid_t	pid;
	int		status;
	int		error;
	bool	stopped;

	error = 0;
	stopped = false;
	while (running > 0)
	{
		pid = waitpid(-1, &status, 0);
		if (pid <= 0)
			break ;
		forget_pid(table, pid);
		running--;
		if (!stopped && (!WIFEXITED(status) || WEXITSTATUS(status) != 0))
		{
			stopped = true;
			if (!WIFEXITED(status) || WEXITSTATUS(status) != 1)
				error = 1;
			kill_philos(table);
		}
	}
	return (error);
}

int	start_dinner(t_table *table)
{
	long	i;
	pid_t	pid;

	if (table->n_limit_meals == 0)
		return (0);
	table->start_simulation = get_time(MILLISECOND) + table->philo_n * 2 + 20;
	i = -1;
	while (++i < table->philo_n)
	{
		pid = fork();
		if (pid == 0)
			philo_process(table, i + 1);
		if (pid < 0)
		{
			error_message("fork failed.\n");
			kill_philos(table);
			wait_philos(table, i);
			return (1);
		}
		table->pids[i] = pid;
	}
	return (wait_philos(table, table->philo_n));
}
