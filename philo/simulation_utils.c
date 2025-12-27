/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:21:53 by ican              #+#    #+#             */
/*   Updated: 2025/09/07 21:21:53 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	determine_end(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->simulation_end);
	philo->end = ft_time();
	pthread_mutex_unlock(&philo->data->simulation_end);
}

void	determine_meal(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->simulation_end);
	philo->meals += 1;
	pthread_mutex_unlock(&philo->data->simulation_end);
}

int	sleeping_situation(t_philo *philo)
{
	if (end_control(philo) || active_flag_control(philo))
		return (1);
	pthread_mutex_lock(&philo->data->writer);
	if (end_control(philo) || active_flag_control(philo))
	{
		pthread_mutex_unlock(&philo->data->writer);
		return (1);
	}
	write_action(philo, 3);
	pthread_mutex_unlock(&philo->data->writer);
	ft_usleep(philo->time_to_sleep);
	return (0);
}

int	thinking_situation(t_philo *philo)
{
	if (end_control(philo) || active_flag_control(philo))
		return (1);
	pthread_mutex_lock(&philo->data->writer);
	if (end_control(philo) || active_flag_control(philo))
	{
		pthread_mutex_unlock(&philo->data->writer);
		return (1);
	}
	write_action(philo, 4);
	pthread_mutex_unlock(&philo->data->writer);
	return (0);
}
