/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fabdelba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/26 18:20:23 by fabdelba          #+#    #+#             */
/*   Updated: 2025/12/26 18:20:45 by fabdelba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_data(t_data *data, int argc, char **argv)
{
	int	i;

	data->nbr_philos = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->must_eat = -1;
	if (argc == 6)
		data->must_eat = ft_atoi(argv[5]);
	data->someone_died = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * data->nbr_philos);
	if (!data->forks)
		return (1);
	data->philos = malloc(sizeof(t_philo) * data->nbr_philos);
	if (!data->philos)
	{
		free(data->forks);
		return (1);
	}
	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->death_mutex, NULL);
	i = 0;
	while (i < data->nbr_philos)
		pthread_mutex_init(&data->forks[i++], NULL);
	return (0);
}

void	start_threads(t_data *data)
{
	int		i;
	t_philo	*philo;

	data->start_time = get_time();
	i = 0;
	while (i < data->nbr_philos)
	{
		philo = &data->philos[i];
		philo->id = i + 1;
		philo->meals_eaten = 0;
		philo->last_meal = get_time();
		philo->left_fork = &data->forks[i];
		philo->right_fork = &data->forks[(i + 1) % data->nbr_philos];
		philo->data = data;
		pthread_create(&philo->thread, NULL, philo_routine, philo);
		i++;
	}
	monitor_philos(data);
	i = 0;
	while (i < data->nbr_philos)
		pthread_join(data->philos[i++].thread, NULL);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 5 && argc != 6)
	{
		printf("Usage: ./philo number_of_philos time_to_die ");
		printf("time_to_eat time_to_sleep [must_eat]\n");
		return (1);
	}
	if (check_valid_args(argv) == 1)
		return (1);
	if (init_data(&data, argc, argv))
		return (1);
	start_threads(&data);
	clean_data(&data);
	return (0);
}
