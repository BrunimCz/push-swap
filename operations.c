/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(t_stack *s)
{
	int	v;
	int	r;

	if (s->size < 2)
		return ;
	v = s->top->value;
	r = s->top->rank;
	s->top->value = s->top->next->value;
	s->top->rank = s->top->next->rank;
	s->top->next->value = v;
	s->top->next->rank = r;
}

void	rotate(t_stack *s, int reverse)
{
	if (s->size < 2)
		return ;
	if (reverse)
		s->top = s->top->prev;
	else
		s->top = s->top->next;
}

static void	emit(int code)
{
	char	*names[11];

	names[SA] = "sa\n";
	names[SB] = "sb\n";
	names[SS] = "ss\n";
	names[PA] = "pa\n";
	names[PB] = "pb\n";
	names[RA] = "ra\n";
	names[RB] = "rb\n";
	names[RR] = "rr\n";
	names[RRA] = "rra\n";
	names[RRB] = "rrb\n";
	names[RRR] = "rrr\n";
	write(1, names[code], 3 + (code >= RRA));
}

void	op(t_ps *p, int code)
{
	if (code == SA || code == SS)
		swap(&p->a);
	if (code == SB || code == SS)
		swap(&p->b);
	if (code == PA)
		push(&p->a, &p->b);
	if (code == PB)
		push(&p->b, &p->a);
	if (code == RA || code == RR || code == RRA || code == RRR)
		rotate(&p->a, code >= RRA);
	if (code == RB || code == RR || code == RRB || code == RRR)
		rotate(&p->b, code >= RRA);
	p->counts[code]++;
	emit(code);
}
