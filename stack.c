/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	clear(t_stack *s)
{
	t_node	*n;

	while (s->size)
	{
		n = s->top;
		s->top = n->next;
		free(n);
		s->size--;
	}
	s->top = NULL;
}

void	fail(t_ps *p)
{
	clear(&p->a);
	clear(&p->b);
	write(2, "Error\n", 6);
	exit(1);
}

void	append(t_ps *p, int value)
{
	t_node	*n;
	t_node	*tail;

	n = malloc(sizeof(t_node));
	if (!n)
		fail(p);
	n->value = value;
	n->rank = 0;
	n->next = n;
	n->prev = n;
	if (p->a.top)
	{
		tail = p->a.top->prev;
		n->next = p->a.top;
		n->prev = tail;
		tail->next = n;
		p->a.top->prev = n;
	}
	else
		p->a.top = n;
	p->a.size++;
}

void	push(t_stack *dst, t_stack *src)
{
	t_node	*n;

	if (!src->size)
		return ;
	n = src->top;
	n->prev->next = n->next;
	n->next->prev = n->prev;
	src->top = n->next;
	if (--src->size == 0)
		src->top = NULL;
	n->next = n;
	n->prev = n;
	if (dst->size)
	{
		n->next = dst->top;
		n->prev = dst->top->prev;
		n->prev->next = n;
		dst->top->prev = n;
	}
	dst->top = n;
	dst->size++;
}
