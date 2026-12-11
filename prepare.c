/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	compare(t_ps *p, t_node *a, double *mistakes, double *pairs)
{
	t_node	*b;

	b = a->next;
	while (b != p->a.top)
	{
		if (a->value == b->value)
			fail(p);
		if (a->value > b->value)
		{
			a->rank++;
			(*mistakes)++;
		}
		else
			b->rank++;
		(*pairs)++;
		b = b->next;
	}
}

void	prepare(t_ps *p)
{
	t_node	*a;
	double	mistakes;
	double	pairs;

	mistakes = 0;
	pairs = 0;
	a = p->a.top;
	while (a)
	{
		compare(p, a, &mistakes, &pairs);
		a = a->next;
		if (a == p->a.top)
			break ;
	}
	if (pairs)
		p->disorder = mistakes / pairs;
}

int	sorted(t_stack *s)
{
	t_node	*n;

	n = s->top;
	if (!n)
		return (1);
	while (n->next != s->top)
	{
		if (n->rank > n->next->rank)
			return (0);
		n = n->next;
	}
	return (1);
}
