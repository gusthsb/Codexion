/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gustde-s <gustde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 16:58:52 by gustde-s          #+#    #+#             */
/*   Updated: 2026/12/08 16:58:53 by gustde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_error(const char *msg)
{
	fprintf(stderr, "Error: %s\n", msg);
	return (1);
}

static int	parse_number(const char *str, long max_val, long *out)
{
	long	val;
	int		digit;

	if (!str || str[0] == '\0')
		return (1);
	val = 0;
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (1);
		digit = *str - '0';
		if (val > (max_val - digit) / 10)
			return (1);
		val = val * 10 + digit;
		str++;
	}
	*out = val;
	return (0);
}

static int	parse_scheduler(const char *str, t_policy *out)
{
	if (strcmp(str, "fifo") == 0)
	{
		*out = POLICY_FIFO;
		return (0);
	}
	if (strcmp(str, "edf") == 0)
	{
		*out = POLICY_EDF;
		return (0);
	}
	return (parse_error("scheduler must be 'fifo' or 'edf'"));
}

static int	parse_timings(char **argv, t_config *cfg)
{
	long	compiles;

	if (parse_number(argv[2], INT_MAX, &cfg->time_to_burnout) != 0)
		return (parse_error("invalid time_to_burnout"));
	if (parse_number(argv[3], INT_MAX, &cfg->time_to_compile) != 0)
		return (parse_error("invalid time_to_compile"));
	if (parse_number(argv[4], INT_MAX, &cfg->time_to_debug) != 0)
		return (parse_error("invalid time_to_debug"));
	if (parse_number(argv[5], INT_MAX, &cfg->time_to_refactor) != 0)
		return (parse_error("invalid time_to_refactor"));
	if (parse_number(argv[6], INT_MAX, &compiles) != 0)
		return (parse_error("invalid number_of_compiles_required"));
	if (parse_number(argv[7], INT_MAX, &cfg->dongle_cooldown) != 0)
		return (parse_error("invalid dongle_cooldown"));
	cfg->compiles_required = (int)compiles;
	return (0);
}

int	parse_args(int argc, char **argv, t_config *cfg)
{
	long	coders;

	if (argc != 9)
		return (parse_error("expected 8 arguments"));
	memset(cfg, 0, sizeof(t_config));
	if (parse_number(argv[1], INT_MAX, &coders) != 0 || coders < 1)
		return (parse_error("invalid number_of_coders"));
	cfg->num_coders = (int)coders;
	if (parse_timings(argv, cfg) != 0)
		return (1);
	if (parse_scheduler(argv[8], &cfg->scheduler) != 0)
		return (1);
	return (0);
}
