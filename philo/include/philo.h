/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 17:25:24 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:01:46 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h> //printf
# include <unistd.h> // usleep, fork
# include <stdlib.h> //malloc, free
# include <pthread.h> //mutex, threads
# include <sys/time.h> //gettimeofday
# include <stdbool.h>
# include <limits.h> //INTMAX
# include <errno.h> //EINVAL

# define RST  "\033[0m"		/* reset */
# define BBLK "\033[1;30m"  /* bold black   */
# define BRED "\033[1;31m"  /* bold red     */
# define BGRN "\033[1;32m"  /* bold green   */
# define BYEL "\033[1;33m"  /* bold yellow  */
# define BBLU "\033[1;34m"  /* bold blue    */
# define BMAG "\033[1;35m"  /* bold magenta */
# define BCYN "\033[1;36m"  /* bold cyan    */
# define BWHT "\033[1;37m"  /* bold white   */

# define DEBUG_MODE 0

typedef enum e_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH,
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

typedef struct s_fork
{
	pthread_mutex_t	fork;
	int				fork_id;
}				t_fork;

typedef struct s_philo
{
	int				id;
	long			meals_counter;
	bool			full;
	long			last_meal_time;
	t_fork			*fork1;
	t_fork			*fork2;
	pthread_t		thread_id;
	pthread_mutex_t	philo_mutex;
	t_table			*table;
}					t_philo;

struct s_table
{
	long			philo_n;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			n_limit_meals;
	long			start_simulation;
	bool			end_simulation;
	bool			all_threads_ready;
	pthread_mutex_t	table_mutex;
	pthread_mutex_t	write_mutex;
	t_fork			*forks;
	t_philo			*philos;
};

int			error_message(char *error);
const char	*input_validation(const char *str);
bool		is_space(char c);
bool		is_digit(char c);
long		ft_atol(const char *str);
int			mutex_error(int status, t_opcode opcode);
int			ft_thread(pthread_t *thread, void *(*foo)(void *), void *data,
				t_opcode opcode);
int			ft_mutex(pthread_mutex_t *mutex, t_opcode opcode);
int			parse_input(t_table *table, char **argv);
int			data_init(t_table *table);
void		set_bool(pthread_mutex_t *mutex, bool *dst, bool value);
bool		get_bool(pthread_mutex_t *mutex, bool *value);
long		get_long(pthread_mutex_t *mutex, long *value);
void		set_long(pthread_mutex_t *mutex, long *dst, long value);
bool		simulation_end(t_table *table);
void		spin_lock(t_table *table);
long		get_time(t_time_code time_code);
void		ft_usleep(long usec, t_table *table);
void		write_philo_status(t_philo_status status, t_philo *philo,
				bool debug);
int			start_dinner(t_table *table);
void		eat(t_philo *philo);
void		thinking(t_philo *philo, bool pre_simulation);
void		de_synchronize_philos(t_philo *philo);
void		monitor_dinner(t_table *table);
void		clean_table(t_table *table, long forks, long philos);

#endif
