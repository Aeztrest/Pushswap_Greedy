/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Number of bits needed to write every rank in [0, n). */
static int	bit_count(int n)
{
	int	bits;

	bits = 0;
	while ((n - 1) >> bits)
		bits++;
	return (bits);
}

/* One radix pass: elements whose bit is 0 go to b, the others rotate to
** the bottom of a, then b is pushed back on top of a. */
static void	radix_pass(t_ps *ps, int bit)
{
	int	left;

	left = ps->a.len;
	while (left > 0)
	{
		if ((ps->a.v[0] >> bit) & 1)
			do_op(ps, OP_RA);
		else
			do_op(ps, OP_PB);
		left--;
	}
	while (ps->b.len > 0)
		do_op(ps, OP_PA);
}

/*
** LSD radix sort on the ranks. Each pass is stable and costs at most 2n
** operations (one pb or ra per element, then one pa per element of b);
** there are ceil(log2 n) passes, so the total is bounded by
** 2n * ceil(log2 n) = O(n log n).
*/
void	sort_radix(t_ps *ps)
{
	int	bit;
	int	bits;

	bits = bit_count(ps->n);
	bit = 0;
	while (bit < bits && !is_sorted(&ps->a))
	{
		radix_pass(ps, bit);
		bit++;
	}
}

/*
** Complex strategy. The greedy insertion is far cheaper than radix sort
** in practice but its worst case is quadratic, so it is first run
** silently; its result is kept only if it stays within the radix bound,
** otherwise radix sort is emitted instead. Whatever happens, the output
** never exceeds 2n * ceil(log2 n) operations: O(n log n).
*/
void	sort_complex(t_ps *ps)
{
	int	bound;
	int	use_greedy;

	bound = 2 * ps->n * bit_count(ps->n);
	ps->silent = 1;
	sort_greedy(ps, 1);
	use_greedy = (ps->total <= bound);
	reset_ps(ps);
	if (use_greedy)
		sort_greedy(ps, 1);
	else
		sort_radix(ps);
}
