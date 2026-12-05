/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:53:47 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:53:47 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

int	ft_sem(sem_t *sem, t_opcode opcode)
{
	if (opcode == WAIT && sem_wait(sem) == -1)
		return (error_message("sem_wait failed.\n"));
	else if (opcode == POST && sem_post(sem) == -1)
		return (error_message("sem_post failed.\n"));
	else if (opcode == CLOSE && sem_close(sem) == -1)
		return (error_message("sem_close failed.\n"));
	else if (opcode != WAIT && opcode != POST && opcode != CLOSE)
		return (error_message("Wrong opcode for semaphore handle.\n"));
	return (0);
}

sem_t	*open_sem(const char *name, unsigned int value)
{
	sem_t	*sem;

	sem_unlink(name);
	sem = sem_open(name, O_CREAT | O_EXCL, 0644, value);
	if (sem == SEM_FAILED)
	{
		error_message("sem_open failed.\n");
		return (NULL);
	}
	sem_unlink(name);
	return (sem);
}
