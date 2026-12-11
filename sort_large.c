/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_large.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	chunk(t_ps *p, int low, int high)
{
	int	left;
	int	rank;

	left = high - low;
	while (left)
	{
		rank = p->a.top->rank;
		if (rank < high)
		{
			op(p, PB);
			if (rank < low + (high - low) / 2 && p->b.size > 1)
				op(p, RB);
			left--;
		}
		else
			op(p, RA);
	}
}

void	medium(t_ps *p)
{
	int	n;
	int	width;
	int	low;
	int	high;

	n = p->a.size;
	width = 1;
	while (width < n / width)
		width++;
	width *= 2;
	low = 0;
	while (low < n)
	{
		high = low + width;
		if (high > n)
			high = n;
		chunk(p, low, high);
		low = high;
	}
	while (n--)
	{
		bring(p, &p->b, n, 1);
		op(p, PA);
	}
}

void	complex_sort(t_ps *p)
{
	int	bit;
	int	n;
	int	i;

	bit = 0;
	n = p->a.size;
	while (((n - 1) >> bit) && !sorted(&p->a))
	{
		i = n;
		while (i--)
		{
			if ((p->a.top->rank >> bit) & 1)
				op(p, RA);
			else
				op(p, PB);
		}
		while (p->b.size)
			op(p, PA);
		bit++;
	}
}
