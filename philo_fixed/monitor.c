/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoneil <aoneil@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 16:47:59 by aoneil            #+#    #+#             */
/*   Updated: 2026/04/29 15:52:56 by aoneil           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_data *data, int i)
{
	long	time_since_meal;

	pthread_mutex_lock(&data->philos[i].meal_lock);
	time_since_meal = get_time_ms() - data->philos[i].last_meal_time;
	pthread_mutex_unlock(&data->philos[i].meal_lock);
	if (time_since_meal > data->time_to_die)
		return (1);
	return (0);
}

static int	check_all_ate(t_data *data)
{
	int	i;
	int	finished;

	if (data->must_eat_count == -1)
		return (0);
	i = -1;
	finished = 0;
	while (++i < data->num_philos)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		if (data->philos[i].meals_eaten >= data->must_eat_count)
			finished++;
		pthread_mutex_unlock(&data->philos[i].meal_lock);
	}
	if (finished == data->num_philos)
		return (1);
	return (0);
}

static void	set_stop(t_data *data)
{
	pthread_mutex_lock(&data->stop_lock);
	data->stop_flag = 1;
	pthread_mutex_unlock(&data->stop_lock);
}

void	monitor_loop(t_data *data)
{
	int	i;

	while (1)
	{
		i = -1;
		while (++i < data->num_philos)
		{
			if (check_death(data, i))
			{
				set_stop(data);
				pthread_mutex_lock(&data->print_lock);
				printf("%ld %d died\n", get_time_ms() - data->start_time,
					data->philos[i].id);
				pthread_mutex_unlock(&data->print_lock);
				return ;
			}
		}
		if (check_all_ate(data))
		{
			set_stop(data);
			return ;
		}
		usleep(500);
	}
}
