/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fabdelba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 15:40:46 by fabdelba          #+#    #+#             */
/*   Updated: 2025/12/21 16:11:50 by fabdelba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	smart_sleep(long long time, t_data *data)
{
	long long	start;

	start = get_time();
	while (!sim_over(data) && get_time() - start < time)
		usleep(100);
}

void	print_status(t_philo *philo, char *status)
{
	pthread_mutex_lock(&philo->data->print_mutex);
	if (!philo->data->someone_died)
	{
		printf("%lld %d %s\n",
			get_time() - philo->data->start_time,
			philo->id, status);
	}
	pthread_mutex_unlock(&philo->data->print_mutex);
}

int	check_arg_is_digit(char *arg)
{
	int	i;

	i = 0;
	while (arg[i] != '\0')
	{
		if (arg[i] < '0' || arg[i] > '9')
			return (1);
		i++;
	}
	return (0);
}

int	check_valid_args(char **argv)
{
	if (ft_atoi(argv[1]) > PHILO_MAX || ft_atoi(argv[1]) <= 0
		|| check_arg_is_digit(argv[1]) == 1)
		return (write(2, "Invalid philosophers number\n", 28), 1);
	if (ft_atoi(argv[2]) <= 0 || check_arg_is_digit(argv[2]) == 1)
		return (write(2, "Invalid time to die\n", 20), 1);
	if (ft_atoi(argv[3]) <= 0 || check_arg_is_digit(argv[3]) == 1)
		return (write(2, "Invalid time to eat\n", 20), 1);
	if (ft_atoi(argv[4]) <= 0 || check_arg_is_digit(argv[4]) == 1)
		return (write(2, "Invalid time to sleep\n", 22), 1);
	if (argv[5] && (ft_atoi(argv[5]) < 0 || check_arg_is_digit(argv[5]) == 1))
		return (write(2, "Invalid number of times each philosopher must eat\n",
				50), 1);
	return (0);
}
