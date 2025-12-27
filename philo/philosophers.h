/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 11:16:14 by ican              #+#    #+#             */
/*   Updated: 2025/04/15 11:16:14 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <limits.h>
# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>

struct	s_data;

typedef struct s_philo
{
	int				id;
	int				meals;
	int				meals_target;
	int				num_philo;
	int				time_to_eat;
	int				time_to_die;
	int				time_to_sleep;
	int				philo_status;
	int				active_flag;
	long			end;
	time_t			start;
	pthread_mutex_t	*l_fork;
	pthread_mutex_t	*r_fork;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				num_philo;
	int				id;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				dead;
	int				eat_must;
	time_t			start;
	pthread_mutex_t	*forks;
	pthread_t		*philo_threads;
	pthread_mutex_t	writer;
	pthread_mutex_t	simulation_end;
	t_philo			*philos;
}	t_data;

int		controller_and_initialization(char **arg, int ac, t_data *data);
int		init_parameters(t_data *data, char **arg, int ac);
void	mutex_initialization(t_data *data);
void	philo__initialization(t_data *data);
void	simulation(t_data *data);
void	*begin_simulation(void *philo);
void	*monitor(void *philo);
void	determine_meal(t_philo *philo);
int		end_control(t_philo *philo);
int		fork_using_situation(t_philo *philo);
int		right_fork(t_philo *philo);
int		left_fork(t_philo *philo);
void	write_action(t_philo *philo, int flag);
int		ft_atoi_limited(const char *str);
int		any_null(const char *str);
int		ft_digit(char *c);
void	determine_end(t_philo *philo);
long	ft_time(void);
void	ft_usleep(int ms);
void	free_all(t_data *data);
void	free_data(t_data *data);
void	free_mutexes(t_data *data);
void	free_threads(t_data *data);
int		fork_using_situation(t_philo *philo);
int		eating_situation(t_philo *philo);
int		sleeping_situation(t_philo *philo);
int		thinking_situation(t_philo *philo);
int		is_philo_full(t_philo *philo);
int		ft_atoi(const char *str);
void	*monitor(void *philo);
int		active_flag_control(t_philo *philo);
long	meals_target_time(t_philo *philo);
void	dead_check(t_philo *philo, int flag);
void	inactive_flag(t_philo *philo, int flag);
void	die_situation(t_philo *philo);
int		check_meals_target(t_philo *philo);
int		check_meals(t_philo *philo);
int		any_null(const char *str);
int		ft_atoi_limited(const char *str);
int		is_space(char c);

#endif