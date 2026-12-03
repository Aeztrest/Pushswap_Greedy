/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Signed number of rotations that brings index idx to the top:
** positive means ra/rb, negative means rra/rrb. */
int	rot_cost(int idx, int len)
{
	if (idx <= len - idx)
		return (idx);
	return (idx - len);
}

/* Operations needed to rotate a by cost_a and b by cost_b, using rr/rrr
** for the part where both go the same way. */
int	move_cost(int cost_a, int cost_b)
{
	int	abs_a;
	int	abs_b;

	abs_a = cost_a;
	if (abs_a < 0)
		abs_a = -abs_a;
	abs_b = cost_b;
	if (abs_b < 0)
		abs_b = -abs_b;
	if ((cost_a >= 0) == (cost_b >= 0))
	{
		if (abs_a > abs_b)
			return (abs_a);
		return (abs_b);
	}
	return (abs_a + abs_b);
}

/* Index of the element that must sit right below value once value is
** pushed on top, so that the stack stays circularly sorted: ascending
** from the top for a, descending from the top for b. */
int	insert_index(t_stack *s, int value, int ascending)
{
	int	i;
	int	best;

	best = -1;
	i = 0;
	while (i < s->len)
	{
		if (ascending && s->v[i] > value
			&& (best < 0 || s->v[i] < s->v[best]))
			best = i;
		if (!ascending && s->v[i] < value
			&& (best < 0 || s->v[i] > s->v[best]))
			best = i;
		i++;
	}
	if (best < 0)
		best = extreme_index(s, ascending);
	return (best);
}

void	rotate_one(t_ps *ps, int is_b, int cost)
{
	while (cost > 0)
	{
		if (is_b)
			do_op(ps, OP_RB);
		else
			do_op(ps, OP_RA);
		cost--;
	}
	while (cost < 0)
	{
		if (is_b)
			do_op(ps, OP_RRB);
		else
			do_op(ps, OP_RRA);
		cost++;
	}
}

void	rotate_both(t_ps *ps, int cost_a, int cost_b)
{
	while (cost_a > 0 && cost_b > 0)
	{
		do_op(ps, OP_RR);
		cost_a--;
		cost_b--;
	}
	while (cost_a < 0 && cost_b < 0)
	{
		do_op(ps, OP_RRR);
		cost_a++;
		cost_b++;
	}
	rotate_one(ps, 0, cost_a);
	rotate_one(ps, 1, cost_b);
}
