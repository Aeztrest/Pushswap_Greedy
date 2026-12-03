/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Simple strategy, insertion sort adaptation, O(n^2) operations.
** Each element is taken from the top of a and inserted at its place in b,
** which is kept sorted (largest on top) by rotating it. When a is empty,
** b is rotated so that its maximum is on top and pushed back to a.
** An insertion costs at most |b| / 2 rotations, so the total is bounded
** by n^2 / 4 + 2n + n / 2. On nearly sorted input consecutive values are
** close to each other, the insertion point barely moves and the cost
** falls towards 2n: like insertion sort, it is O(n + inversions).
*/
void	sort_simple(t_ps *ps)
{
	int	target;

	if (is_sorted(&ps->a))
		return ;
	while (ps->a.len > 0)
	{
		if (ps->b.len > 0)
		{
			target = insert_index(&ps->b, ps->a.v[0], 0);
			rotate_one(ps, 1, rot_cost(target, ps->b.len));
		}
		do_op(ps, OP_PB);
	}
	rotate_one(ps, 1, rot_cost(extreme_index(&ps->b, 0), ps->b.len));
	while (ps->b.len > 0)
		do_op(ps, OP_PA);
}
