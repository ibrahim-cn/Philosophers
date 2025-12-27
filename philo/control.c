/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 01:43:35 by ican              #+#    #+#             */
/*   Updated: 2025/09/10 01:43:35 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	ac_check(int ac)
{
	if (ac != 5 && ac != 6)
	{
		write(2, "Amount of argument is invalid!\n", 31);
		return (1);
	}
	return (0);
}

static int	controller(char **arg, int ac)
{
	int	i;

	i = 1;
	while (i < ac)
	{
		if (ft_digit(arg[i]) == 1 || ft_atoi_limited(arg[i]) == 1
			|| any_null(arg[i]) == 1)
		{
			write(2, "Error: Invalid arguments!\n", 26);
			return (1);
		}
		if (ft_atoi(arg[i]) <= 0)
		{
			write(2, "Error: Invalid arguments!\n", 26);
			return (1);
		}
		i++;
	}
	return (0);
}

int	controller_and_initialization(char **arg, int ac, t_data *data)
{
	if (ac_check(ac))
	{
		return (1);
	}
	if (controller(arg, ac))
	{
		return (1);
	}
	if (init_parameters(data, arg, ac) == 1)
	{
		printf("Error: Invalid arguments.");
		return (1);
	}
	mutex_initialization(data);
	philo__initialization(data);
	return (0);
}

int	any_null(const char *str)
{
	if (!str || str[0] == '\0')
		return (1);
	else
		return (0);
}

int	ft_digit(char *c)
{
	int	i;

	i = 0;
	while (c[i] != '\0')
	{
		if (c[i] <= '9' && c[i] >= '0')
			i++;
		else
		{
			return (1);
		}
	}
	return (0);
}
