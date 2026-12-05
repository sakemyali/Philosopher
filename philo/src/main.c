/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 17:25:29 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/05 23:31:56 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

int	main(int argc, char **argv)
{
	t_table	table;

	if (argc == 5 || argc == 6)
	{
		if (parse_input(&table, argv) || data_init(&table)
			|| start_dinner(&table))
			return (1);
	}
	else
	{
		error_message("Invalid arguments, follow the example:\n"
			BGRN"./philo 200 800 800 [10]\n"RST);
		return (1);
	}
	return (0);
}
