/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 17:56:40 by mosakura          #+#    #+#             */
/*   Updated: 2026/07/18 15:32:35 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

inline bool	is_digit(char c)
{
    return (c >= '0' && c <= '9');
}

inline bool	is_space(char c)
{
    return ((c >= 9 && c <= 13) || c == 32);
}

void sync_all_threads(t_table *table)
{
    while (!get_bool(&table->table_mutex, &table->all_threads_ready));
}

long gettime(t_time_code time_code)
{
    struct timeval  tv;

    if(gettimeofday(&tv, NULL))
        error_message("gettimeofday failed\n");
    if(time_code == SECOND)
        return (tv.tv_sec + (tv.tv_usec / 1e6));
    else if(time_code == MILLISECOND == time_code)
        return ((tv.tv_sec * 1e3) + (tv.tv_usec / 1e3));
    else if (MICROSECOND == time_code)
        return ((tv.tv_sec * 1e6) + tv.tv_usec);
    else
        error_message("gettime input wrong\n");
    return (1);
}