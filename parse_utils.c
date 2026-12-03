/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ezakyure <ezakyure@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:00:00 by ezakyure          #+#    #+#             */
/*   Updated: 2026/12/03 12:00:00 by ezakyure         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

/* Number of space separated words in s. */
int	count_tokens(char *s)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] && is_space(s[i]))
			i++;
		if (s[i])
			count++;
		while (s[i] && !is_space(s[i]))
			i++;
	}
	return (count);
}

/* Reads one integer starting at s[*i]: optional sign, digits only, within
** the int range, followed by a space or the end of the string. */
static int	parse_token(char *s, int *i, int *ok)
{
	long	n;
	int		sign;

	sign = 1;
	n = 0;
	if (s[*i] == '+' || s[*i] == '-')
	{
		if (s[*i] == '-')
			sign = -1;
		(*i)++;
	}
	if (s[*i] < '0' || s[*i] > '9')
		*ok = 0;
	while (*ok && s[*i] >= '0' && s[*i] <= '9')
	{
		n = n * 10 + (s[*i] - '0');
		if (n * sign > INT_MAX || n * sign < INT_MIN)
			*ok = 0;
		(*i)++;
	}
	if (s[*i] && !is_space(s[*i]))
		*ok = 0;
	return ((int)(n * sign));
}

/* Appends every integer of s to nums, starting at nums[*idx]. */
int	fill_tokens(char *s, int *nums, int *idx)
{
	int	i;
	int	ok;

	i = 0;
	ok = 1;
	while (s[i])
	{
		while (s[i] && is_space(s[i]))
			i++;
		if (!s[i])
			break ;
		nums[*idx] = parse_token(s, &i, &ok);
		if (!ok)
			return (0);
		(*idx)++;
	}
	return (1);
}

int	has_duplicates(int *nums, int n)
{
	int	i;
	int	j;

	i = -1;
	while (++i < n - 1)
	{
		j = i;
		while (++j < n)
		{
			if (nums[i] == nums[j])
				return (1);
		}
	}
	return (0);
}
