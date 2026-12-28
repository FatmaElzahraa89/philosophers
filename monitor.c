/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fabdelba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 15:36:34 by fabdelba          #+#    #+#             */
/*   Updated: 2025/12/21 16:37:37 by fabdelba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_data *data, int i, long long now)
{
	pthread_mutex_lock(&data->death_mutex);
	if (now - data->philos[i].last_meal > data->time_to_die)
	{
		pthread_mutex_lock(&data->print_mutex);
		data->someone_died = 1;
		printf("%lld %d died\n",
			now - data->start_time,
			data->philos[i].id);
		pthread_mutex_unlock(&data->print_mutex);
		pthread_mutex_unlock(&data->death_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->death_mutex);
	return (0);
}

static int	check_all_ate(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nbr_philos)
	{
		pthread_mutex_lock(&data->death_mutex);
		if (data->philos[i].meals_eaten < data->must_eat)
		{
			pthread_mutex_unlock(&data->death_mutex);
			return (0);
		}
		pthread_mutex_unlock(&data->death_mutex);
		i++;
	}
	return (1);
}

static void	announce_all_ate(t_data *data)
{
	pthread_mutex_lock(&data->death_mutex);
	pthread_mutex_lock(&data->print_mutex);
	data->someone_died = 1;
	printf("All philosophers have eaten at least %d times\n",
		data->must_eat);
	pthread_mutex_unlock(&data->print_mutex);
	pthread_mutex_unlock(&data->death_mutex);
}

int	sim_over(t_data *data)
{
	int	over;

	pthread_mutex_lock(&data->death_mutex);
	over = data->someone_died;
	pthread_mutex_unlock(&data->death_mutex);
	return (over);
}

void	monitor_philos(t_data *data)
{
	int			i;
	long long	now;

	while (!sim_over(data))
	{
		i = 0;
		while (i < data->nbr_philos)
		{
			now = get_time();
			if (check_death(data, i, now))
				return ;
			i++;
		}
		if (data->must_eat != -1 && check_all_ate(data))
		{
			announce_all_ate(data);
			return ;
		}
		usleep(1000);
	}
}
