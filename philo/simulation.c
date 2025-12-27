/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:52:44 by ican              #+#    #+#             */
/*   Updated: 2025/09/07 19:52:44 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	active_flag_control(t_philo *philo)
{
	int	tmp;

	pthread_mutex_lock(&philo->data->simulation_end);
	tmp = philo->active_flag;
	pthread_mutex_unlock(&philo->data->simulation_end);
	return (tmp);
}

int	end_control(t_philo *philo)
{
	int	tmp;

	pthread_mutex_lock(&philo->data->simulation_end);
	tmp = philo->data->dead;
	pthread_mutex_unlock(&philo->data->simulation_end);
	return (tmp);
}

void	*begin_simulation(void *philo)
{
	t_philo	*tmp;

	tmp = (t_philo *)philo;
	determine_end(tmp);
	pthread_mutex_lock(&tmp->data->simulation_end);
	tmp->start = ft_time();
	pthread_mutex_unlock(&tmp->data->simulation_end);
	while (!end_control(tmp))
	{
		if (fork_using_situation(tmp) == 1)
			return (NULL);
		if (eating_situation(tmp) == 1)
			return (NULL);
		if (sleeping_situation(tmp) == 1)
			return (NULL);
		if (thinking_situation(tmp) == 1)
			return (NULL);
		if (end_control(tmp) == 1 || active_flag_control(tmp) == 1)
			return (NULL);
	}
	return (NULL);
}

void	simulation(t_data *data)
{
	int			i;
	pthread_t	tmp;

	i = 0;
	data->philo_threads = malloc(sizeof(pthread_t) * data->num_philo);
	while (i < data->num_philo)
	{
		pthread_create(&data->philo_threads[i], NULL,
			begin_simulation, (void *)&data->philos[i]);
		i += 2;
	}
	usleep(200);
	i = 1;
	while (i < data->num_philo)
	{
		pthread_create(&data->philo_threads[i], NULL,
			begin_simulation, (void *)&data->philos[i]);
		i += 2;
	}
	pthread_create(&tmp, NULL, monitor, (void *)data->philos);
	pthread_join(tmp, NULL);
}
