/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoneil <aoneil@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 23:41:05 by aoneil            #+#    #+#             */
/*   Updated: 2026/05/03 14:21:04 by aoneil           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup(t_data *data)
{
	int	i;

	if (!data)
		return ;
	i = 0;
	while (i < data->num_philos)
	{
		if (data->philos && data->philos[i].thread)
			pthread_join(data->philos[i].thread, NULL);
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&data->philos[i].meal_lock);
		i++;
	}
	pthread_mutex_destroy(&data->stop_lock);
	pthread_mutex_destroy(&data->print_lock);
	free(data->forks);
	free(data->philos);
}

// void	cleanup(t_data *data)
// {
// 	int	i;

// 	i = 0;
// 	while (i < data->num_philos)
// 	{
// 		pthread_mutex_destroy(&data->forks[i]);
// 		pthread_mutex_destroy(&data->philos[i].meal_lock);
// 		i++;
// 	}
// 	pthread_mutex_destroy(&data->stop_lock);
// 	pthread_mutex_destroy(&data->print_lock);
// 	free(data->forks);
// 	free(data->philos);
// }