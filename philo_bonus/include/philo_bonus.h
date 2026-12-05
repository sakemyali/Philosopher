/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:50:41 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 01:25:11 by mosakura         ###   ########.fr       */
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
# include <string.h>

# define RST "\033[0m"
# define BGRN "\033[1;32m"

# define SEM_FORKS "/philo_forks"
# define SEM_WRITE "/philo_write"
# define SEM_TAKE "/philo_take"
# define SEM_MEAL "/philo_meal_"

typedef enum e_opcode
{
	WAIT,
	POST,
	CLOSE,
}			t_opcode;

typedef enum e_time_code
{
	SECOND,
	MILLISECOND,
	MICROSECOND,
}			t_time_code;

typedef enum e_philo_status
{
	EATING,
	SLEEPING,
	THINKING,
	TAKE_FIRST_FORK,
	TAKE_SECOND_FORK,
	DIED,
}			t_philo_status;

typedef struct s_table	t_table;

typedef struct s_philo
{
	int			id;
	long		meals_counter;
	bool		full;
	long		last_meal_time;
	sem_t		*meal_sem;
	pthread_t	monitor;
	t_table		*table;
}				t_philo;

struct s_table
{
	long		philo_n;
	long		time_to_die;
	long		time_to_eat;
	long		time_to_sleep;
	long		n_limit_meals;
	long		start_simulation;
	pid_t		*pids;
	sem_t		*forks;
	sem_t		*write_sem;
	sem_t		*take_sem;
	t_philo		philo;
};

int			error_message(char *error);
const char	*input_validation(const char *str);
bool		is_space(char c);
bool		is_digit(char c);
long		ft_atol(const char *str);
int			parse_input(t_table *table, char **argv);
long		get_time(t_time_code time_code);
void		ft_usleep(long usec);
int			ft_sem(sem_t *sem, t_opcode opcode);
sem_t		*open_sem(const char *name, unsigned int value);
int			data_init(t_table *table);
void		clean_table(t_table *table);
void		write_philo_status(t_philo_status status, t_philo *philo);
void		eat(t_philo *philo);
void		thinking(t_philo *philo, bool pre_simulation);
void		de_synchronize_philos(t_philo *philo);
void		philo_process(t_table *table, int id);
int			start_dinner(t_table *table);
int			start_monitor(t_philo *philo);

#endif
