/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 19:59:24 by ican              #+#    #+#             */
/*   Updated: 2025/09/10 22:20:31 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	inactive_flag(t_philo *philo, int flag)
{
	pthread_mutex_lock(&philo->data->simulation_end);
	philo->active_flag = flag;
	pthread_mutex_unlock(&philo->data->simulation_end);
}

void	dead_check(t_philo *philo, int flag)
{
	pthread_mutex_lock(&philo->data->simulation_end);
	philo->data->dead = flag;
	pthread_mutex_unlock(&philo->data->simulation_end);
}

long	meals_target_time(t_philo *philo)
{
	long	tmp;

	pthread_mutex_lock(&philo->data->simulation_end);
	tmp = philo->end;
	pthread_mutex_unlock(&philo->data->simulation_end);
	return (tmp);
}

void	die_situation(t_philo *philo)
{
	int	i;

	i = 0;
	dead_check(philo, 1);
	while (philo->num_philo > i)
	{
		inactive_flag(&philo->data->philos[i], 1);
		i++;
	}
	pthread_mutex_lock(&philo->data->writer);
	write_action(philo, 5);
}

void	*monitor(void *philo)
{
	int		i;
	t_philo	*tmp;
	long	time;

	tmp = (t_philo *)philo;
	i = 0;
	while (!end_control(&tmp[0]))
	{
		i = 0;
		while (tmp->num_philo > i)
		{
			time = ft_time();
			if (tmp[i].time_to_die < time - meals_target_time(&tmp[i]))
			{
				die_situation(&tmp[i]);
				pthread_mutex_unlock(&tmp[i].data->writer);
				return (NULL);
			}
			i++;
		}
		if (is_philo_full(tmp) || active_flag_control(tmp))
			return (NULL);
	}
	return (NULL);
}
