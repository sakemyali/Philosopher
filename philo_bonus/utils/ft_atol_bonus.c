/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atol_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mosakura <mosakura@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 00:50:41 by mosakura          #+#    #+#             */
/*   Updated: 2026/12/06 00:50:41 by mosakura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo_bonus.h"

long	ft_atol(const char *str)
{
	long	n;

	n = 0;
	str = input_validation(str);
	if (!str)
		return (-1);
	while (is_digit(*str))
		n = (n * 10) + (*str++ - '0');
	if (n > INT_MAX)
	{
		error_message("The value is too big to run.\n");
		return (-1);
	}
	return (n);
}
