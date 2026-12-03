/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

# define OP_COUNT 11

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR
}	t_op;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef struct s_input
{
	int			*nums;
	int			n;
	int			bench;
	int			has_strategy;
	t_strategy	strategy;
}	t_input;

/* A stack is an array whose index 0 is the top. */
typedef struct s_stack
{
	int	*v;
	int	len;
}	t_stack;

/* Whole program state: both stacks, the input ranks and op counters. */
typedef struct s_ps
{
	t_stack	a;
	t_stack	b;
	int		*ranks;
	int		n;
	int		silent;
	int		total;
	int		count[OP_COUNT];
}	t_ps;

/* A candidate move of the greedy strategy: push a[idx] to its place in b. */
typedef struct s_move
{
	int	idx;
	int	cost_a;
	int	cost_b;
	int	cost;
}	t_move;

/* parse.c, parse_utils.c */
int			parse_input(int argc, char **argv, t_input *in);
int			count_tokens(char *s);
int			fill_tokens(char *s, int *nums, int *idx);
int			has_duplicates(int *nums, int n);

/* stack.c */
int			init_ps(t_ps *ps, int *nums, int n);
void		reset_ps(t_ps *ps);
void		free_ps(t_ps *ps);

/* ops.c */
void		do_op(t_ps *ps, t_op op);

/* moves.c */
int			rot_cost(int idx, int len);
int			move_cost(int cost_a, int cost_b);
int			insert_index(t_stack *s, int value, int ascending);
void		rotate_one(t_ps *ps, int is_b, int cost);
void		rotate_both(t_ps *ps, int cost_a, int cost_b);

/* sort_utils.c */
int			is_sorted(t_stack *s);
int			extreme_index(t_stack *s, int want_min);
void		sort_three(t_ps *ps);
int			chunk_count(int n);

/* sort_simple.c, sort_greedy.c, sort_complex.c */
void		sort_simple(t_ps *ps);
void		sort_greedy(t_ps *ps, int chunks);
void		sort_radix(t_ps *ps);
void		sort_complex(t_ps *ps);

/* bench.c */
const char	*op_name(int op);
void		print_bench(t_ps *ps, t_strategy asked, t_strategy used,
				double disorder);

/* utils.c */
int			ft_strlen(const char *s);
int			ft_strcmp(const char *s1, const char *s2);
void		ft_putchar_fd(char c, int fd);
void		ft_putstr_fd(const char *s, int fd);
void		ft_putnbr_fd(long n, int fd);

#endif
