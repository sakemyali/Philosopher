/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_error.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 16:45:02 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/05 22:58:46 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

int	ft_mutex(pthread_mutex_t *mutex, t_opcode opcode)
{
	if (opcode == LOCK)
		return (mutex_error(pthread_mutex_lock(mutex), opcode));
	else if (opcode == UNLOCK)
		return (mutex_error(pthread_mutex_unlock(mutex), opcode));
	else if (opcode == INIT)
		return (mutex_error(pthread_mutex_init(mutex, NULL), opcode));
	else if (opcode == DESTROY)
		return (mutex_error(pthread_mutex_destroy(mutex), opcode));
	return (error_message("Wrong opcode for mutex handle.\n"));
}

int	ft_thread(pthread_t *thread, void *(*foo)(void *), void *data,
		t_opcode opcode)
{
	if (opcode == CREATE)
		return (mutex_error(pthread_create(thread, NULL, foo, data), opcode));
	else if (opcode == JOIN)
		return (mutex_error(pthread_join(*thread, NULL), opcode));
	else if (opcode == DETACH)
		return (mutex_error(pthread_detach(*thread), opcode));
	return (error_message("Wrong opcode for thread_handle: \n"
			"use <CREATE> <JOIN> <DETACH>\n"));
}
