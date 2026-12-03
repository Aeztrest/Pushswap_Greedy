/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_greedy.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Cost of bringing a[idx] to the top of a while rotating b so that the
** element lands at its sorted place in b after a pb. */
static t_move	eval_move(t_ps *ps, int idx)
{
	t_move	m;

	m.idx = idx;
	m.cost_a = rot_cost(idx, ps->a.len);
	m.cost_b = 0;
	if (ps->b.len > 0)
		m.cost_b = rot_cost(insert_index(&ps->b, ps->a.v[idx], 0),
				ps->b.len);
	m.cost = move_cost(m.cost_a, m.cost_b);
	return (m);
}

/* Cheapest move among the elements of a whose rank is in [lo, hi).
** cost is -1 when no such element is left in a. */
static t_move	best_move(t_ps *ps, int lo, int hi)
{
	t_move	best;
	t_move	cur;
	int		i;

	best.cost = -1;
	i = 0;
	while (i < ps->a.len)
	{
		if (ps->a.v[i] >= lo && ps->a.v[i] < hi)
		{
			cur = eval_move(ps, i);
			if (best.cost < 0 || cur.cost < best.cost)
				best = cur;
		}
		i++;
	}
	return (best);
}

/* Pushes all but three elements to b, one rank chunk at a time. The
** candidates are the elements of the current chunk and of the next two;
** the window moves on once the current chunk has left a. */
static void	push_to_b(t_ps *ps, int chunks)
{
	int		size;
	int		lo;
	t_move	m;

	size = (ps->n + chunks - 1) / chunks;
	lo = 0;
	while (ps->a.len > 3)
	{
		m = best_move(ps, lo, lo + size);
		if (m.cost < 0)
		{
			lo += size;
			continue ;
		}
		m = best_move(ps, lo, lo + 3 * size);
		rotate_both(ps, m.cost_a, m.cost_b);
		do_op(ps, OP_PB);
	}
}

/* Pushes b back on a, each element right above its successor, then
** rotates a so that the smallest element is on top. */
static void	push_back_to_a(t_ps *ps)
{
	int	target;

	while (ps->b.len > 0)
	{
		target = insert_index(&ps->a, ps->b.v[0], 1);
		rotate_one(ps, 0, rot_cost(target, ps->a.len));
		do_op(ps, OP_PA);
	}
	rotate_one(ps, 0, rot_cost(extreme_index(&ps->a, 1), ps->a.len));
}

/*
** Greedy insertion sort, the engine of the medium and complex strategies.
** With chunks = 1 every element of a is a candidate. With about sqrt(n)
** chunks (medium strategy) only the elements of three consecutive rank
** chunks are: b receives its elements chunk by chunk, so an insertion
** into b costs at most three chunks of rotations, O(sqrt(n)), and
** collecting one chunk costs about one turn of a, O(n). The total is
** O(n * sqrt(n)) operations.
*/
void	sort_greedy(t_ps *ps, int chunks)
{
	if (is_sorted(&ps->a))
		return ;
	push_to_b(ps, chunks);
	sort_three(ps);
	push_back_to_a(ps);
}
