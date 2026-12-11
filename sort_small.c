/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bring(t_ps *p, t_stack *s, int rank, int is_b)
{
	t_node	*n;
	int		i;
	int		code;

	n = s->top;
	i = 0;
	while (n->rank != rank)
	{
		n = n->next;
		i++;
	}
	code = RA + is_b;
	if (i > s->size / 2)
		code = RRA + is_b;
	while (s->top->rank != rank)
		op(p, code);
}

static void	three(t_ps *p)
{
	int	a;
	int	b;
	int	c;

	a = p->a.top->rank;
	b = p->a.top->next->rank;
	c = p->a.top->prev->rank;
	if (a > b && a > c)
		op(p, RA);
	else if (b > a && b > c)
		op(p, RRA);
	if (p->a.top->rank > p->a.top->next->rank)
		op(p, SA);
}

void	small(t_ps *p)
{
	int	rank;

	rank = 0;
	while (p->a.size > 3)
	{
		bring(p, &p->a, rank, 0);
		rank++;
		op(p, PB);
	}
	if (p->a.size == 3)
		three(p);
	else if (!sorted(&p->a))
		op(p, SA);
	while (p->b.size)
		op(p, PA);
}

void	simple(t_ps *p)
{
	int	rank;

	rank = 0;
	while (!sorted(&p->a))
	{
		bring(p, &p->a, rank, 0);
		rank++;
		op(p, PB);
	}
	while (p->b.size)
		op(p, PA);
}
