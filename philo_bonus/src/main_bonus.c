/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:50:41 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:58:12 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

int	main(int argc, char **argv)
{
	t_table	table;
	int		status;

	if (argc == 5 || argc == 6)
	{
		if (parse_input(&table, argv) || data_init(&table))
			return (1);
		status = start_dinner(&table);
		clean_table(&table);
		return (status);
	}
	else
	{
		error_message("Invalid arguments, follow the example:\n"
			BGRN"./philo_bonus 5 800 200 200 [7]"RST"\n");
		return (1);
	}
}
