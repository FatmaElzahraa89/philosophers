/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fabdelba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 18:20:56 by fabdelba          #+#    #+#             */
/*   Updated: 2025/12/26 18:21:07 by fabdelba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	take_forks(t_philo *philo)
{
	if (pthread_mutex_lock(philo->left_fork) != 0)
		return (0);
	print_status(philo, "has taken a fork");
	while (!sim_over(philo->data))
	{
		if (pthread_mutex_trylock(philo->right_fork) == 0)
			break ;
		usleep(500);
	}
	if (sim_over(philo->data))
	{
		pthread_mutex_unlock(philo->left_fork);
		return (0);
	}
	print_status(philo, "has taken a fork");
	return (1);
}

static void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->death_mutex);
	philo->last_meal = get_time();
	pthread_mutex_unlock(&philo->data->death_mutex);
	print_status(philo, "is eating");
	smart_sleep(philo->data->time_to_eat, philo->data);
	pthread_mutex_lock(&philo->data->death_mutex);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->death_mutex);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(1000);
	while (!sim_over(philo->data))
	{
		print_status(philo, "is thinking");
		if (!take_forks(philo))
			return (NULL);
		eat(philo);
		if (sim_over(philo->data))
			return (NULL);
		print_status(philo, "is sleeping");
		smart_sleep(philo->data->time_to_sleep, philo->data);
	}
	return (NULL);
}
