/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	run(t_ps *p)
{
	p->used = p->mode;
	if (!p->mode || p->mode == 4)
	{
		if (p->disorder < 0.2)
			p->used = 1;
		else if (p->disorder < 0.5)
			p->used = 2;
		else
			p->used = 3;
	}
	if (sorted(&p->a))
		return ;
	if (p->a.size <= 5)
		small(p);
	else if (p->used == 1)
		simple(p);
	else if (p->used == 2)
		medium(p);
	else
		complex_sort(p);
}

static void	init(t_ps *p)
{
	int	i;

	p->a.top = NULL;
	p->a.size = 0;
	p->b.top = NULL;
	p->b.size = 0;
	p->mode = 0;
	p->bench = 0;
	p->used = 0;
	p->disorder = 0;
	i = 0;
	while (i < 11)
		p->counts[i++] = 0;
}

int	main(int ac, char **av)
{
	t_ps	p;

	init(&p);
	if (ac == 1)
		return (0);
	parse(&p, ac, av);
	if (!p.a.size)
		return (0);
	prepare(&p);
	run(&p);
	if (p.bench)
		benchmark(&p);
	clear(&p.a);
	clear(&p.b);
	return (0);
}
