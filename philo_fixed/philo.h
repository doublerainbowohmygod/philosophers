/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoneil <aoneil@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/06 21:06:31 by aoneil            #+#    #+#             */
/*   Updated: 2026/04/29 16:46:26 by aoneil           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

typedef struct s_data	t_data;

typedef struct s_philio
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_t		thread;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	int				num_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	long			start_time;
	int				stop_flag;
	pthread_mutex_t	stop_lock;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	*forks;
	t_philo			*philos;
}	t_data;

/* parse.c */
int		parse_args(t_data *data, int ac, char **av);

/* init.c */
int		init_data(t_data *data);

/* utils.c */
long	get_time_ms(void);
void	smart_usleep(long ms);
void	print_status(t_philo *philo, char *msg);
int		is_stopped(t_data *data);

/* actions.c */
void	take_forks(t_philo *philo);
void	eat(t_philo *philo);
void	release_forks(t_philo *philo);
void	think(t_philo *philo);

/* routine.c */
void	*philosopher_routine(void *arg);

/* monitor */
void	monitor_loop(t_data *data);

/* cleanup */
void	cleanup(t_data *data);

#endif