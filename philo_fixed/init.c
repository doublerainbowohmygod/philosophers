/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoneil <aoneil@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 16:47:59 by aoneil            #+#    #+#             */
/*   Updated: 2026/05/03 15:52:16 by aoneil           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_philos);
	if (!data->forks)
		return (1);
	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

static void	assign_forks(t_data *data, int i)
{
	data->philos[i].left_fork = &data->forks[i];
	data->philos[i].right_fork = &data->forks[(i + 1) % data->num_philos];
}

static int	init_philos(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * data->num_philos);
	if (!data->philos)
		return (1);
	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal_time = data->start_time;
		data->philos[i].data = data;
		if (pthread_mutex_init(&data->philos[i].meal_lock, NULL) != 0)
			return (1);
		assign_forks(data, i);
		i++;
	}
	return (0);
}

int	init_data(t_data *data)
{
	data->start_time = get_time_ms() + (data->num_philos * 2) + 50;
	if (pthread_mutex_init(&data->stop_lock, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->print_lock, NULL) != 0)
		return (1);
	if (init_forks(data) != 0)
		return (1);
	if (init_philos(data) != 0)
		return (1);
	return (0);
}

// int	init_data(t_data *data)
// {
// 	data->start_time = get_time_ms() + (data->num_philos * 2) + 50;
// 	data->stop_flag = 0;
// 	if (pthread_mutex_init(&data->stop_lock, NULL) != 0)
// 		return (1);
// 	if (pthread_mutex_init(&data->print_lock, NULL) != 0)
// 	{
// 		pthread_mutex_destroy(&data->stop_lock);
// 		return (1);
// 	if (init_forks(data) != 0)
// 	{
// 		pthread_mutex_destroy(&data->print_lock);
// 		pthread_mutex_destroy(&data->stop_lock);
// 		return (1);
// 	}
// 	if (init_philos(data) != 0)
// 	{
// 		pthread_mutex_destroy(&data->print_lock);
// 		pthread_mutex_destroy(&data->stop_lock);
// 		free(data->forks);
// 		data->forks = NULL;
// 		return (1);
// 	}
// 	return (0);
// }