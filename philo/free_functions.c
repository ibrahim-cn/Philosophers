/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_functions.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 03:04:19 by ican              #+#    #+#             */
/*   Updated: 2025/09/08 03:04:19 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	free_threads(t_data *data)
{
	int	i;

	i = 0;
	while (data->num_philo > i)
	{
		pthread_join(data->philo_threads[i], NULL);
		i++;
	}
}

void	free_mutexes(t_data *data)
{
	int	i;

	i = 0;
	while (data->num_philo > i)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->writer);
	pthread_mutex_destroy(&data->simulation_end);
}

void	free_data(t_data *data)
{
	free(data->philos);
	free(data->forks);
	free(data->philo_threads);
}

void	free_all(t_data *data)
{
	free_threads(data);
	free_mutexes(data);
	free_data(data);
}
