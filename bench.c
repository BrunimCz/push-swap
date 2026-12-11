/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	putstr(char *s)
{
	while (*s)
		write(2, s++, 1);
}

void	putnum(unsigned long n)
{
	char	c;

	if (n >= 10)
		putnum(n / 10);
	c = '0' + n % 10;
	write(2, &c, 1);
}

static void	strategy(t_ps *p)
{
	putstr("[bench] strategy: ");
	if (!p->mode || p->mode == 4)
		putstr("Adaptive / ");
	if (p->used == 1)
		putstr("Simple / O(n^2)\n");
	else if (p->used == 2)
		putstr("Medium / O(n sqrt(n))\n");
	else
		putstr("Complex / O(n log n)\n");
}

static void	counts(t_ps *p)
{
	char	*names[11];
	int		i;

	names[0] = "sa";
	names[1] = "sb";
	names[2] = "ss";
	names[3] = "pa";
	names[4] = "pb";
	names[5] = "ra";
	names[6] = "rb";
	names[7] = "rr";
	names[8] = "rra";
	names[9] = "rrb";
	names[10] = "rrr";
	i = -1;
	while (++i < 11)
	{
		putstr("[bench] ");
		putstr(names[i]);
		putstr(": ");
		putnum(p->counts[i]);
		putstr("\n");
	}
}

void	benchmark(t_ps *p)
{
	unsigned long	d;
	unsigned long	total;
	int				i;

	d = (unsigned long)(p->disorder * 10000 + 0.5);
	putstr("[bench] disorder: ");
	putnum(d / 100);
	putstr(".");
	if (d % 100 < 10)
		putstr("0");
	putnum(d % 100);
	putstr("%\n");
	strategy(p);
	total = 0;
	i = -1;
	while (++i < 11)
		total += p->counts[i];
	putstr("[bench] total_ops: ");
	putnum(total);
	putstr("\n");
	counts(p);
}
