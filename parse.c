/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Returns 1 if arg is a known flag, 0 if it is not a flag, -1 on error. */
static int	parse_flag(char *arg, t_input *in)
{
	t_strategy	s;

	if (ft_strcmp(arg, "--bench") == 0)
	{
		if (in->bench)
			return (-1);
		in->bench = 1;
		return (1);
	}
	if (ft_strcmp(arg, "--adaptive") == 0)
		s = ADAPTIVE;
	else if (ft_strcmp(arg, "--simple") == 0)
		s = SIMPLE;
	else if (ft_strcmp(arg, "--medium") == 0)
		s = MEDIUM;
	else if (ft_strcmp(arg, "--complex") == 0)
		s = COMPLEX;
	else
		return (0);
	if (in->has_strategy)
		return (-1);
	in->has_strategy = 1;
	in->strategy = s;
	return (1);
}

/* Consumes the leading flags; returns the index of the first number
** argument, or -1 when a flag is repeated. */
static int	parse_flags(int argc, char **argv, t_input *in)
{
	int	i;
	int	r;

	i = 1;
	while (i < argc)
	{
		r = parse_flag(argv[i], in);
		if (r == -1)
			return (-1);
		if (r == 0)
			break ;
		i++;
	}
	return (i);
}

/* Total number of integers in the arguments, -1 if one of them is empty. */
static int	count_all_tokens(int first, int argc, char **argv)
{
	int	total;
	int	count;

	total = 0;
	while (first < argc)
	{
		count = count_tokens(argv[first]);
		if (count == 0)
			return (-1);
		total += count;
		first++;
	}
	return (total);
}

static int	read_numbers(int first, int argc, char **argv, t_input *in)
{
	int	idx;

	in->n = count_all_tokens(first, argc, argv);
	if (in->n < 0)
		return (0);
	if (in->n == 0)
		return (1);
	in->nums = malloc(sizeof(int) * in->n);
	if (in->nums == NULL)
		return (0);
	idx = 0;
	while (first < argc)
	{
		if (!fill_tokens(argv[first], in->nums, &idx))
			return (0);
		first++;
	}
	return (!has_duplicates(in->nums, in->n));
}

/* Fills in from argv. Returns 1 on success; on failure prints Error,
** frees everything and returns 0. */
int	parse_input(int argc, char **argv, t_input *in)
{
	int	first;

	in->nums = NULL;
	in->n = 0;
	in->bench = 0;
	in->has_strategy = 0;
	in->strategy = ADAPTIVE;
	first = parse_flags(argc, argv, in);
	if (first > 0 && read_numbers(first, argc, argv, in))
		return (1);
	free(in->nums);
	ft_putstr_fd("Error\n", 2);
	return (0);
}
