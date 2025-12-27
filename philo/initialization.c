/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialization.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:14:18 by ican              #+#    #+#             */
/*   Updated: 2025/09/07 19:14:18 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\v' || c == '\f' || c == '\r');
}

int	init_parameters(t_data *data, char **arg, int ac)
{
	data->num_philo = ft_atoi(arg[1]);
	data->time_to_die = ft_atoi(arg[2]);
	data->time_to_eat = ft_atoi(arg[3]);
	data->time_to_sleep = ft_atoi(arg[4]);
	data->start = ft_time();
	data->dead = 0;
	data->eat_must = -1;
	if (ac == 6)
		data->eat_must = ft_atoi(arg[5]);
	if (ac == 6 && ft_atoi(arg[5]) <= 0)
		return (1);
	return (0);
}

void	mutex_initialization(t_data *data)
{
	int	i;

	i = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_philo);
	while (i < data->num_philo)
	{
		pthread_mutex_init(&data->forks[i], NULL);
		i++;
	}
	pthread_mutex_init(&data->writer, NULL);
	pthread_mutex_init(&data->simulation_end, NULL);
}

void	philo__initialization(t_data *data)
{
	int	i;

	i = 0;
	data->philos = malloc(sizeof(t_philo) * data->num_philo);
	while (i < data->num_philo)
	{
		data->philos[i].id = i;
		data->philos[i].num_philo = data->num_philo;
		data->philos[i].meals = 0;
		data->philos[i].meals_target = data->eat_must;
		data->philos[i].time_to_eat = data->time_to_eat;
		data->philos[i].time_to_die = data->time_to_die;
		data->philos[i].time_to_sleep = data->time_to_sleep;
		data->philos[i].philo_status = 0;
		data->philos[i].active_flag = 0;
		data->philos[i].start = ft_time();
		data->philos[i].end = data->philos[i].start;
		data->philos[i].l_fork = &data->forks[data->philos[i].id];
		data->philos[i].r_fork = &data->forks[(data->philos[i].id + 1)
			% data->num_philo];
		data->philos[i].data = data;
		i++;
	}
}
