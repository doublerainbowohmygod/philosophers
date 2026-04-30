/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoneil <aoneil@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 16:47:59 by aoneil            #+#    #+#             */
/*   Updated: 2026/04/30 09:48:00 by aoneil           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 1)
	{
		pthread_mutex_lock(philo->right_fork);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		print_status(philo, "has taken a fork");
	}
}

void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal_time = get_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_lock);
	print_status(philo, "is eating");
	smart_usleep(philo->data->time_to_eat);
}

void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	think(t_philo *philo)
{
	long	think_time;

	print_status(philo, "is thinking");
	if (philo->data->num_philos % 2 == 0)
		return ;
	think_time = (philo->data->time_to_die
			- philo->data->time_to_eat
			- philo->data->time_to_sleep);
	if (think_time < 0)
		think_time = 0;
	usleep(think_time * 500);
}

// void	think(t_philo *philo)
// {
// 	print_status(philo, "is thinking");
// 	if (philo->data->num_philos % 2 == 1)
// 		smart_usleep(philo->data->time_to_eat);
// }

// void	think(t_philo *philo)
// {
// 	// long	think_time;

// 	print_status(philo, "is thinking");
// 	if (philo->data->num_philos % 2 == 1)
// 	{
// 		// think_time = philo->data->time_to_die - philo->data->time_to_eat
// 		// 		- philo->data->time_to_sleep - 10;
// 		// if (think_time > 0)
// 		// 	smart_usleep(think_time / 2);

// 		// usleep(500);

// 		smart_usleep(philo->data->time_to_eat);
// 	}
// }

// void	think(t_philo *philo)
// {
// 	long	time_since_meal;
// 	long	think_time;

// 	print_status(philo, "is thinking");
// 	if (philo->data->num_philos % 2 == 0)
// 		return ;
// 	pthread_mutex_lock(&philo->meal_lock);
// 	time_since_meal = get_time_ms() - philo->last_meal_time;
// 	pthread_mutex_unlock(&philo->meal_lock);
// 	think_time = philo->data->time_to_eat * 2 - time_since_meal;
// 	if (think_time > 0)
// 		smart_usleep(think_time);
// }
// 