/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:50:41 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:50:41 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"
#include <stdbool.h>
#include <stdlib.h>

static const char	*input_error(char *error)
{
	error_message(error);
	return (NULL);
}

const char	*input_validation(const char *str)
{
	size_t		len;
	const char	*n;

	len = 0;
	while (is_space(*str))
		str++;
	if (*str == '+')
		str++;
	else if (*str == '-')
		return (input_error("Please only use positive numbers.\n"));
	if (!is_digit(*str))
		return (input_error("Invalid input, please enter valid digits.\n"));
	n = str;
	while (is_digit(*str))
	{
		str++;
		len++;
	}
	while (is_space(*str))
		str++;
	if (*str)
		return (input_error("Invalid input, please enter valid digits.\n"));
	if (len > 10)
		return (input_error("The value is too big to run.\n"));
	return (n);
}

static int	parse_arg(const char *str, long *dst, long scale)
{
	*dst = ft_atol(str);
	if (*dst < 0)
		return (1);
	*dst *= scale;
	return (0);
}

int	parse_input(t_table *table, char **argv)
{
	table->n_limit_meals = -1;
	if (parse_arg(argv[1], &table->philo_n, 1)
		|| parse_arg(argv[2], &table->time_to_die, 1e3)
		|| parse_arg(argv[3], &table->time_to_eat, 1e3)
		|| parse_arg(argv[4], &table->time_to_sleep, 1e3))
		return (1);
	if (table->philo_n == 0)
		return (error_message("There must be at least one philosopher.\n"));
	if (table->time_to_die < 6e4
		|| table->time_to_eat < 6e4
		|| table->time_to_sleep < 6e4)
		return (error_message("Time values cannot be below 60ms.\n"));
	if (argv[5] && parse_arg(argv[5], &table->n_limit_meals, 1))
		return (1);
	return (0);
}
