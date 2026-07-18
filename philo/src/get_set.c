/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_set.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 14:23:53 by mosakura          #+#    #+#             */
/*   Updated: 2026/07/18 14:32:27 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

void set_bool(pthread_mutex_t *mutex, bool *dest, bool value)
{
    ft_mutex(mutex, LOCK);
    *dest = value;
    ft_mutex(mutex, UNLOCK);
}

bool get_bool(pthread_mutex_t *mutex, bool *value)
{
    bool res;

    ft_mutex(mutex, LOCK);
    res = *value;
    ft_mutex(mutex, UNLOCK);
    return (res);
}

void set_long(pthread_mutex_t *mutex, long *dest, long value)
{
    ft_mutex(mutex, LOCK);
    *dest = value;
    ft_mutex(mutex, UNLOCK);
}

long get_long(pthread_mutex_t *mutex, long *value)
{
    long res;

    ft_mutex(mutex, LOCK);
    res = *value;
    ft_mutex(mutex, UNLOCK);
    return (res);
}

bool simulation_finished(t_table *table)
{
    return(get_bool(&table->table_mutex, &table->end_simulation));
}