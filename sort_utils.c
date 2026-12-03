/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *s)
{
	int	i;

	i = 0;
	while (i + 1 < s->len)
	{
		if (s->v[i] > s->v[i + 1])
			return (0);
		i++;
	}
	return (1);
}

/* Index of the minimum (want_min) or of the maximum of the stack. */
int	extreme_index(t_stack *s, int want_min)
{
	int	i;
	int	best;

	best = 0;
	i = 1;
	while (i < s->len)
	{
		if (want_min && s->v[i] < s->v[best])
			best = i;
		if (!want_min && s->v[i] > s->v[best])
			best = i;
		i++;
	}
	return (best);
}

/* Sorts the two or three elements left in a with at most two operations:
** send the maximum to the bottom, then swap the top two if needed. */
void	sort_three(t_ps *ps)
{
	int	max;

	if (ps->a.len == 3)
	{
		max = extreme_index(&ps->a, 0);
		if (max == 0)
			do_op(ps, OP_RA);
		else if (max == 1)
			do_op(ps, OP_RRA);
	}
	if (ps->a.len >= 2 && ps->a.v[0] > ps->a.v[1])
		do_op(ps, OP_SA);
}

/* Number of rank chunks of the medium strategy: about sqrt(n) / 5, at
** least 4. The divisor was tuned to minimise the operation count. */
int	chunk_count(int n)
{
	int	root;

	root = 1;
	while ((root + 1) * (root + 1) <= n)
		root++;
	if (root / 5 < 4)
		return (4);
	return (root / 5);
}
