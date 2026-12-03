/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(t_stack *s)
{
	int	tmp;

	if (s->len < 2)
		return ;
	tmp = s->v[0];
	s->v[0] = s->v[1];
	s->v[1] = tmp;
}

static void	push(t_stack *from, t_stack *to)
{
	int	i;

	if (from->len == 0)
		return ;
	i = to->len;
	while (i > 0)
	{
		to->v[i] = to->v[i - 1];
		i--;
	}
	to->v[0] = from->v[0];
	to->len++;
	i = 0;
	while (i < from->len - 1)
	{
		from->v[i] = from->v[i + 1];
		i++;
	}
	from->len--;
}

static void	rotate(t_stack *s, int reverse)
{
	int	tmp;
	int	i;

	if (s->len < 2)
		return ;
	if (reverse)
	{
		tmp = s->v[s->len - 1];
		i = s->len - 1;
		while (i > 0)
		{
			s->v[i] = s->v[i - 1];
			i--;
		}
		s->v[0] = tmp;
		return ;
	}
	tmp = s->v[0];
	i = 0;
	while (i < s->len - 1)
	{
		s->v[i] = s->v[i + 1];
		i++;
	}
	s->v[s->len - 1] = tmp;
}

static void	apply_op(t_ps *ps, t_op op)
{
	if (op == OP_SA || op == OP_SS)
		swap(&ps->a);
	if (op == OP_SB || op == OP_SS)
		swap(&ps->b);
	if (op == OP_PA)
		push(&ps->b, &ps->a);
	if (op == OP_PB)
		push(&ps->a, &ps->b);
	if (op == OP_RA || op == OP_RR)
		rotate(&ps->a, 0);
	if (op == OP_RB || op == OP_RR)
		rotate(&ps->b, 0);
	if (op == OP_RRA || op == OP_RRR)
		rotate(&ps->a, 1);
	if (op == OP_RRB || op == OP_RRR)
		rotate(&ps->b, 1);
}

/* The only way the sorts touch the stacks: apply, count and print. */
void	do_op(t_ps *ps, t_op op)
{
	apply_op(ps, op);
	ps->count[op]++;
	ps->total++;
	if (!ps->silent)
	{
		ft_putstr_fd(op_name(op), 1);
		ft_putchar_fd('\n', 1);
	}
}
