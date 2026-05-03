/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoneil <aoneil@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 16:47:59 by aoneil            #+#    #+#             */
/*   Updated: 2026/04/29 15:47:49 by aoneil           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_isdigit(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static long	ft_atol(char *str)
{
	long	res;
	int		i;

	res = 0;
	i = 0;
	if (str[i] == '+')
		i++;
	while (str[i])
	{
		res = res * 10 + (str[i] - '0');
		if (res > 2147483647)
			return (-1);
		i++;
	}
	return (res);
}

static int	check_arg(char *str)
{
	long	val;

	if (!ft_isdigit(str))
		return (0);
	val = ft_atol(str);
	if (val <= 0)
		return (0);
	return (1);
}

int	parse_args(t_data *data, int ac, char**av)
{
	int	i;

	if (ac < 5 || ac > 6)
		return (write(2, "Error: wrong  number of args\n", 28), 1);
	i = 0;
	while (++i < ac)
	{
		if (!check_arg(av[i]))
			return (write(2, "Error: invalid argument\n", 24), 1);
	}
	data->num_philos = (int)ft_atol(av[1]);
	data->time_to_die = ft_atol(av[2]);
	data->time_to_eat = ft_atol(av[3]);
	data->time_to_sleep = ft_atol(av[4]);
	data->must_eat_count = -1;
	if (ac == 6)
		data->must_eat_count = (int)ft_atol(av[5]);
	data->stop_flag = 0;
	return (0);
}
