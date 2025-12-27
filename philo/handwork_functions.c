/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handwork_functions.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 21:23:00 by ican              #+#    #+#             */
/*   Updated: 2025/09/07 21:23:00 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static const char	*skip_ws(const char *s)
{
	while (*s && is_space(*s))
		s++;
	return (s);
}

static int	read_sign(const char **s)
{
	int	sign;

	sign = 1;
	if (**s == '+' || **s == '-')
	{
		if (**s == '-')
			sign = -1;
		(*s)++;
	}
	return (sign);
}

static int	push_digit(long *result, int sign, int d)
{
	if (*result > (LONG_MAX - d) / 10)
		return (1);
	*result = (*result * 10) + d;
	if (sign == 1 && *result > INT_MAX)
		return (1);
	if (sign == -1 && - *result < INT_MIN)
		return (1);
	return (0);
}

int	ft_atoi_limited(const char *str)
{
	long	result;
	int		sign;
	int		seen_digit;

	result = 0;
	seen_digit = 0;
	if (!str)
		return (1);
	str = skip_ws(str);
	sign = read_sign(&str);
	while (*str >= '0' && *str <= '9')
	{
		if (push_digit(&result, sign, *str - '0'))
			return (1);
		seen_digit = 1;
		str++;
	}
	if (!seen_digit || *str != '\0')
		return (1);
	return (0);
}

int	ft_atoi(const char *str)
{
	int	res;
	int	s;

	res = 1;
	s = 0;
	while (*str == '\t' || *str == '\n' || *str == '\v'
		|| *str == '\f' || *str == '\r' || *str == ' ')
		str++;
	if (*str == '-')
	{
		res = res * -1;
		str++;
	}
	else if (*str == '+')
		str++;
	if (*str == '-' || *str == '+')
		return (0);
	while (*str >= '0' && *str <= '9')
	{
		s = (s * 10);
		s = s + (*str - '0');
		str++;
	}
	return (s * res);
}
