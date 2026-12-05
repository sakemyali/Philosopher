/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 17:25:29 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:08:38 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

int	main(int argc, char **argv)
{
	t_table	table;
	int		status;

	if (argc == 5 || argc == 6)
	{
		if (parse_input(&table, argv) || data_init(&table))
			return (1);
		status = start_dinner(&table);
		clean_table(&table, table.philo_n, table.philo_n);
		return (status);
	}
	else
	{
		error_message("Invalid arguments, follow the example:\n"
			BGRN"./philo 5 800 200 200 [7]"RST"\n");
		return (1);
	}
	return (0);
}
