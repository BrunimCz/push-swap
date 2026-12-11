/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

int	equal(char *a, char *b)
{
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return (*a == *b);
}

static int	integer(t_ps *p, char **s)
{
	long	n;
	int		sign;

	n = 0;
	sign = 1;
	if (**s == '-' || **s == '+')
	{
		if (**s == '-')
			sign = -1;
		(*s)++;
	}
	if (**s < '0' || **s > '9')
		fail(p);
	while (**s >= '0' && **s <= '9')
	{
		n = n * 10 + **s - '0';
		if (n * sign > INT_MAX || n * sign < INT_MIN)
			fail(p);
		(*s)++;
	}
	if (**s && !space(**s))
		fail(p);
	return ((int)(n * sign));
}

static void	argument(t_ps *p, char *s)
{
	while (space(*s))
		s++;
	if (!*s)
		fail(p);
	while (*s)
	{
		append(p, integer(p, &s));
		while (space(*s))
			s++;
	}
}

void	parse(t_ps *p, int ac, char **av)
{
	int	i;
	int	mode;

	i = 0;
	while (++i < ac)
	{
		mode = 0;
		if (equal(av[i], "--simple"))
			mode = 1;
		else if (equal(av[i], "--medium"))
			mode = 2;
		else if (equal(av[i], "--complex"))
			mode = 3;
		else if (equal(av[i], "--adaptive"))
			mode = 4;
		if (mode && p->mode)
			fail(p);
		if (mode)
			p->mode = mode;
		else if (equal(av[i], "--bench") && !p->bench)
			p->bench = 1;
		else
			argument(p, av[i]);
	}
}
