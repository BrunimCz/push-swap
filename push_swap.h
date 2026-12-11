/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brualexa <brualexa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:21:00 by brualexa          #+#    #+#             */
/*   Updated: 2026/11/30 16:21:00 by brualexa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_node
{
	int				value;
	int				rank;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_stack;

typedef struct s_ps
{
	t_stack			a;
	t_stack			b;
	unsigned long	counts[11];
	int				mode;
	int				bench;
	int				used;
	double			disorder;
}	t_ps;

enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
};

void	clear(t_stack *s);
void	fail(t_ps *p);
void	append(t_ps *p, int value);
void	parse(t_ps *p, int ac, char **av);
int		equal(char *a, char *b);
int		space(char c);
void	prepare(t_ps *p);
int		sorted(t_stack *s);
void	push(t_stack *dst, t_stack *src);
void	swap(t_stack *s);
void	rotate(t_stack *s, int reverse);
void	op(t_ps *p, int code);
void	bring(t_ps *p, t_stack *s, int rank, int is_b);
void	small(t_ps *p);
void	simple(t_ps *p);
void	medium(t_ps *p);
void	complex_sort(t_ps *p);
void	benchmark(t_ps *p);
void	putstr(char *s);
void	putnum(unsigned long n);
#endif
