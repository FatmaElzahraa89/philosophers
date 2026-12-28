/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fabdelba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 12:18:28 by fabdelba          #+#    #+#             */
/*   Updated: 2025/12/22 12:18:33 by fabdelba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>

# define PHILO_MAX 200

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_meal;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	int				nbr_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	int				someone_died;
	long long		start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	death_mutex;
	t_philo			*philos;
}	t_data;

void		*philo_routine(void *arg);
void		monitor_philos(t_data *data);
int			sim_over(t_data *data);
int			init_data(t_data *data, int argc, char **argv);
void		start_threads(t_data *data);
long long	get_time(void);
void		smart_sleep(long long time, t_data *data);
void		print_status(t_philo *philo, char *status);
void		clean_data(t_data *data);
int			take_forks(t_philo *philo);
int			check_arg_is_digit(char *arg);
int			check_valid_args(char **argv);
int			ft_atoi(const char *nptr);
#endif
