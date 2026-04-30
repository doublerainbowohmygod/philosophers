/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoneil <aoneil@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 16:47:59 by aoneil            #+#    #+#             */
/*   Updated: 2026/04/30 11:42:16 by aoneil           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_alone(t_philo *philo)
{
	if (philo->data->num_philos == 1)
	{
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");
		smart_usleep(philo->data->time_to_die);
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	return (0);
}

void	*philosopher_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (get_time_ms() < philo->data->start_time)
		usleep(100);
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal_time = philo->data->start_time;
	pthread_mutex_unlock(&philo->meal_lock);
	if (is_alone(philo))
		return (NULL);
	if (philo->id % 2 == 1)
		usleep(philo->data->time_to_eat * 900 + 1000);
	while (!is_stopped(philo->data))
	{
		take_forks(philo);
		eat(philo);
		release_forks(philo);
		print_status(philo, "is sleeping");
		smart_usleep(philo->data->time_to_sleep);
		if (is_stopped(philo->data))
			break ;
		think(philo);
	}
	return (NULL);
}

// void	*philosopher_routine(void *arg)
// {
// 	t_philo	*philo;

// 	philo = (t_philo *)arg;
// 	pthread_mutex_lock(&philo->meal_lock);
// 	philo->last_meal_time = get_time_ms();
// 	pthread_mutex_unlock(&philo->meal_lock);
// 	if (is_alone(philo))
// 		return (NULL);
// 	if (philo->id % 2 == 1)
// 		usleep(philo->data->time_to_eat * 900 + 1000);
// 	while (!is_stopped(philo->data))
// 	{
// 		take_forks(philo);
// 		eat(philo);
// 		release_forks(philo);
// 		if (is_stopped(philo->data))
// 			break ;
// 		print_status(philo, "is sleeping");
// 		smart_usleep(philo->data->time_to_sleep);
// 		if (is_stopped(philo->data))
// 			break ;
// 		think(philo);
// 	}
// 	return (NULL);
// }

// void	*philosopher_routine(void *arg)
// {
// 	t_philo	*philo;

// 	philo = (t_philo *)arg;
// 	pthread_mutex_lock(&philo->meal_lock);
// 	philo->last_meal_time = get_time_ms();
// 	pthread_mutex_unlock(&philo->meal_lock);
// 	if (is_alone(philo))
// 		return (NULL);
// 	if (philo->id % 2 == 0)
// 		smart_usleep(philo->data->time_to_eat / 2);
// 	while (!is_stopped(philo->data))
// 	{
// 		take_forks(philo);
// 		eat(philo);
// 		release_forks(philo);
// 		if (is_stopped(philo->data))
// 			break ;
// 		print_status(philo, "is sleeping");
// 		smart_usleep(philo->data->time_to_sleep);
// 		if (is_stopped(philo->data))
// 			break ;
// 		think(philo);
// 	}
// 	return (NULL);
// }