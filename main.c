/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Fraction of pairs (i < j) with nums[i] > nums[j], as the subject defines. */
static double	compute_disorder(int *nums, int n)
{
	long	mistakes;
	long	pairs;
	int		i;
	int		j;

	if (n < 2)
		return (0.0);
	mistakes = 0;
	pairs = 0;
	i = -1;
	while (++i < n - 1)
	{
		j = i;
		while (++j < n)
		{
			pairs++;
			if (nums[i] > nums[j])
				mistakes++;
		}
	}
	return ((double)mistakes / (double)pairs);
}

static t_strategy	pick_strategy(t_strategy asked, double disorder)
{
	if (asked != ADAPTIVE)
		return (asked);
	if (disorder < 0.2)
		return (SIMPLE);
	if (disorder < 0.5)
		return (MEDIUM);
	return (COMPLEX);
}

static void	run_strategy(t_ps *ps, t_strategy used)
{
	if (used == SIMPLE)
		sort_simple(ps);
	else if (used == MEDIUM)
		sort_greedy(ps, chunk_count(ps->n));
	else
		sort_complex(ps);
}

int	main(int argc, char **argv)
{
	t_input		in;
	t_ps		ps;
	double		disorder;
	t_strategy	used;

	if (!parse_input(argc, argv, &in))
		return (1);
	if (in.n == 0)
		return (0);
	disorder = compute_disorder(in.nums, in.n);
	used = pick_strategy(in.strategy, disorder);
	if (!init_ps(&ps, in.nums, in.n))
	{
		free(in.nums);
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	run_strategy(&ps, used);
	if (in.bench)
		print_bench(&ps, in.strategy, used, disorder);
	free_ps(&ps);
	free(in.nums);
	return (0);
}
