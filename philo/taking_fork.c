/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   taking_fork.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 19:59:03 by ican              #+#    #+#             */
/*   Updated: 2025/09/11 18:41:21 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	eating_situation(t_philo *philo)
{
	if (end_control(philo) || active_flag_control(philo))
		return (1);
	pthread_mutex_lock(&philo->data->writer);
	if (end_control(philo) || active_flag_control(philo))
	{
		pthread_mutex_unlock(&philo->data->writer);
		pthread_mutex_unlock(philo->l_fork);
		pthread_mutex_unlock(philo->r_fork);
		return (1);
	}
	write_action(philo, 2);
	pthread_mutex_unlock(&philo->data->writer);
	determine_end(philo);
	determine_meal(philo);
	ft_usleep(philo->time_to_eat);
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
	return (0);
}

int	fork_using_situation(t_philo *philo)
{
	int	tmp;
	int	tmp1;

	if (end_control(philo) || active_flag_control(philo))
		return (1);
	tmp = right_fork(philo);
	if (tmp == 1)
		return (1);
	if (philo->num_philo == 1)
	{
		ft_usleep(philo->time_to_die);
		pthread_mutex_unlock(philo->r_fork);
		return (1);
	}
	tmp1 = left_fork(philo);
	if (tmp1 == 1)
		return (1);
	return (0);
}

int	right_fork(t_philo *philo)
{
	pthread_mutex_lock(philo->r_fork);
	if (end_control(philo) || active_flag_control(philo))
	{
		pthread_mutex_unlock(philo->r_fork);
		return (1);
	}
	pthread_mutex_lock(&philo->data->writer);
	if (end_control(philo) || active_flag_control(philo))
	{
		pthread_mutex_unlock(philo->r_fork);
		pthread_mutex_unlock(&philo->data->writer);
		return (1);
	}
	write_action(philo, 1);
	pthread_mutex_unlock(&philo->data->writer);
	return (0);
}

int	left_fork(t_philo *philo)
{
	pthread_mutex_lock(philo->l_fork);
	if (end_control(philo) || active_flag_control(philo))
	{
		pthread_mutex_unlock(philo->r_fork);
		pthread_mutex_unlock(philo->l_fork);
		return (1);
	}
	pthread_mutex_lock(&philo->data->writer);
	if (end_control(philo) || active_flag_control(philo))
	{
		pthread_mutex_unlock(philo->r_fork);
		pthread_mutex_unlock(philo->l_fork);
		pthread_mutex_unlock(&philo->data->writer);
		return (1);
	}
	write_action(philo, 1);
	pthread_mutex_unlock(&philo->data->writer);
	return (0);
}
