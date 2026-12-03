/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

const char	*op_name(int op)
{
	const char	*names[OP_COUNT];

	names[OP_SA] = "sa";
	names[OP_SB] = "sb";
	names[OP_SS] = "ss";
	names[OP_PA] = "pa";
	names[OP_PB] = "pb";
	names[OP_RA] = "ra";
	names[OP_RB] = "rb";
	names[OP_RR] = "rr";
	names[OP_RRA] = "rra";
	names[OP_RRB] = "rrb";
	names[OP_RRR] = "rrr";
	return (names[op]);
}

static const char	*strategy_name(t_strategy s)
{
	if (s == SIMPLE)
		return ("simple");
	if (s == MEDIUM)
		return ("medium");
	if (s == COMPLEX)
		return ("complex");
	return ("adaptive");
}

/* Prints ratio as a percentage with two decimals, e.g. 49.93% */
static void	print_percent(double ratio)
{
	int	hundredths;

	hundredths = (int)(ratio * 10000.0 + 0.5);
	ft_putnbr_fd(hundredths / 100, 2);
	ft_putchar_fd('.', 2);
	if (hundredths % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(hundredths % 100, 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(t_strategy asked, t_strategy used)
{
	ft_putstr_fd("strategy: ", 2);
	ft_putstr_fd(strategy_name(asked), 2);
	if (asked == ADAPTIVE)
	{
		ft_putstr_fd(" -> ", 2);
		ft_putstr_fd(strategy_name(used), 2);
	}
	if (used == SIMPLE)
		ft_putstr_fd(" (O(n^2))\n", 2);
	else if (used == MEDIUM)
		ft_putstr_fd(" (O(n * sqrt(n)))\n", 2);
	else
		ft_putstr_fd(" (O(n log n))\n", 2);
}

void	print_bench(t_ps *ps, t_strategy asked, t_strategy used,
		double disorder)
{
	int	i;

	ft_putstr_fd("disorder: ", 2);
	print_percent(disorder);
	print_strategy(asked, used);
	ft_putstr_fd("operations: ", 2);
	ft_putnbr_fd(ps->total, 2);
	ft_putchar_fd('\n', 2);
	i = 0;
	while (i < OP_COUNT)
	{
		ft_putstr_fd(op_name(i), 2);
		ft_putchar_fd('=', 2);
		ft_putnbr_fd(ps->count[i], 2);
		if (++i < OP_COUNT)
			ft_putchar_fd(' ', 2);
	}
	ft_putchar_fd('\n', 2);
}
