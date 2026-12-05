/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:50:41 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:50:41 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <semaphore.h>
# include <fcntl.h>
# include <signal.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <stdbool.h>
# include <limits.h>

# define RST "\033[0m"
# define BGRN "\033[1;32m"

typedef enum e_time_code
{
	SECOND,
	MILLISECOND,
	MICROSECOND,
}			t_time_code;

typedef struct s_table
{
	long	philo_n;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	long	n_limit_meals;
}			t_table;

int			error_message(char *error);
const char	*input_validation(const char *str);
bool		is_space(char c);
bool		is_digit(char c);
long		ft_atol(const char *str);
int			parse_input(t_table *table, char **argv);
long		get_time(t_time_code time_code);
void		ft_usleep(long usec);

#endif
