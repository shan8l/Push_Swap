/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hqasqas <hqasqas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 19:07:33 by mel-shdo          #+#    #+#             */
/*   Updated: 2026/02/16 13:30:53 by hqasqas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static	void	push_stack(t_stack **a, t_stack **b)
{
	t_stack	*node;

	if (!b || !*b)
		return ;
	node = *b;
	*b = node->next;
	if (*b)
		(*b)->prev = NULL;
	node->next = *a;
	if (*a)
		(*a)->prev = node;
	node->prev = NULL;
	*a = node;
}

void	pa(t_stack **a, t_stack **b)
{
	push_stack(a, b);
	get_stats()->pa++;
	if (get_stats()->print_ops)
		write(1, "pa\n", 3);
}

void	pb(t_stack **a, t_stack **b)
{
	push_stack(b, a);
	get_stats()->pb++;
	if (get_stats()->print_ops)
		write(1, "pb\n", 3);
}
