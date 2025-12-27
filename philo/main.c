/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 01:43:26 by ican              #+#    #+#             */
/*   Updated: 2025/09/10 01:43:26 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	ft_usleep(int ms)
{
	long	time;

	time = ft_time();
	usleep(ms * 500);
	while (ft_time() - time < ms)
		usleep(100);
}

long	ft_time(void)
{
	struct timeval	tv;
	long			res;

	gettimeofday(&tv, NULL);
	res = 1000 * (size_t)tv.tv_sec + (size_t)tv.tv_usec / 1000;
	return (res);
}

int	main(int ac, char **arg)
{
	t_data	data;
	int		tmp;

	tmp = controller_and_initialization(arg, ac, &data);
	if (tmp)
		return (1);
	simulation(&data);
	free_all(&data);
	return (0);
}
