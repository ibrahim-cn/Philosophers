/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 19:58:55 by ican              #+#    #+#             */
/*   Updated: 2025/09/10 21:59:48 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	write_action_v2(t_philo *philo, int flag)
{
	if (flag == 3)
	{
		printf("%ld %d is sleeping\n", ft_time()
			- philo->data->start, philo->id + 1);
		return ;
	}
	if (flag == 4)
	{
		printf("%ld %d is thinking\n", ft_time()
			- philo->data->start, philo->id + 1);
		return ;
	}
	if (flag == 5)
	{
		printf("%ld %d died\n", ft_time() - philo->data->start, philo->id + 1);
		return ;
	}
}

void	write_action(t_philo *philo, int flag)
{
	if (flag == 1)
	{
		printf("%ld %d has taken a fork\n", ft_time()
			- philo->data->start, philo->id + 1);
		return ;
	}
	if (flag == 2)
	{
		printf("%ld %d is eating\n", ft_time()
			- philo->data->start, philo->id + 1);
		return ;
	}
	if (flag != 2 && flag != 1)
	{
		write_action_v2(philo, flag);
		return ;
	}
}

int	check_meals_target(t_philo *philo)
{
	int	tmp;

	pthread_mutex_lock(&philo->data->simulation_end);
	tmp = philo->meals_target;
	pthread_mutex_unlock(&philo->data->simulation_end);
	return (tmp);
}

int	check_meals(t_philo *philo)
{
	int	tmp;

	pthread_mutex_lock(&philo->data->simulation_end);
	tmp = philo->meals;
	pthread_mutex_unlock(&philo->data->simulation_end);
	return (tmp);
}

int	is_philo_full(t_philo *philo)
{
	int	i;
	int	tmp;

	if (check_meals(philo) != -1 && check_meals_target(philo) > 0)
	{
		tmp = 1;
		i = 0;
		while (philo->num_philo > i)
		{
			if (check_meals(&philo[i]) < check_meals_target(&philo[i]))
				tmp = 0;
			i++;
		}
		if (tmp == 1)
		{
			i = 0;
			while (philo->num_philo > i)
			{
				inactive_flag(&philo[i], 1);
				i++;
			}
			return (1);
		}
	}
	return (0);
}
