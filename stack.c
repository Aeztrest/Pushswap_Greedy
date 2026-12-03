/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Number of input values smaller than value: its rank in [0, n). */
static int	rank_of(int *nums, int n, int value)
{
	int	rank;
	int	i;

	rank = 0;
	i = 0;
	while (i < n)
	{
		if (nums[i] < value)
			rank++;
		i++;
	}
	return (rank);
}

/* Every algorithm works on ranks instead of raw values: sorting the
** ranks sorts the values, and ranks are what radix sort needs. */
int	init_ps(t_ps *ps, int *nums, int n)
{
	int	i;

	ps->n = n;
	ps->ranks = malloc(sizeof(int) * n);
	ps->a.v = malloc(sizeof(int) * n);
	ps->b.v = malloc(sizeof(int) * n);
	if (ps->ranks == NULL || ps->a.v == NULL || ps->b.v == NULL)
	{
		free_ps(ps);
		return (0);
	}
	i = 0;
	while (i < n)
	{
		ps->ranks[i] = rank_of(nums, n, nums[i]);
		i++;
	}
	reset_ps(ps);
	return (1);
}

/* Puts the ranks back on a, empties b and clears the counters. */
void	reset_ps(t_ps *ps)
{
	int	i;

	i = 0;
	while (i < ps->n)
	{
		ps->a.v[i] = ps->ranks[i];
		i++;
	}
	ps->a.len = ps->n;
	ps->b.len = 0;
	ps->silent = 0;
	ps->total = 0;
	i = 0;
	while (i < OP_COUNT)
		ps->count[i++] = 0;
}

void	free_ps(t_ps *ps)
{
	free(ps->ranks);
	free(ps->a.v);
	free(ps->b.v);
}
