/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hqasqas <hqasqas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 18:04:22 by mel-shdo          #+#    #+#             */
/*   Updated: 2026/02/16 14:05:08 by hqasqas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

static int	parse_flag(char *arg, t_strategy *mode, int *bench)
{
	if (ft_strncmp(arg, "--", 2) != 0)
		return (0);
	if (ft_strcmp(arg, "--simple") == 0)
		*mode = START_SIMPLE;
	else if (ft_strcmp(arg, "--medium") == 0)
		*mode = START_MEDIUM;
	else if (ft_strcmp(arg, "--complex") == 0)
		*mode = START_COMPLEX;
	else if (ft_strcmp(arg, "--adaptive") == 0)
		*mode = START_ADAPTIVE;
	else if (ft_strcmp(arg, "--bench") == 0)
		*bench = 1;
	else
		return (0);
	return (1);
}

static void	execute_sort(t_stack **a, t_stack **b, t_strategy mode)
{
	int	size;

	size = stack_size(*a);
	if (size == 2)
	{
		if ((*a)->content > (*a)->next->content)
			sa(a);
	}
	else if (size == 3)
		sort_three(a);
	else
	{
		if (mode == START_ADAPTIVE)
			sort_adaptive(a, b);
		else if (mode == START_SIMPLE)
			sort_simple(a, b);
		else if (mode == START_MEDIUM)
			sort_medium(a, b);
		else if (mode == START_COMPLEX)
			sort_complex(a, b);
	}
}

static void	init_ctx(t_ctx *c)
{
	c->a = NULL;
	c->b = NULL;
	c->mode = START_ADAPTIVE;
	c->bench = 0;
	c->i = 1;
	c->disorder = 0.0;
	get_stats()->print_ops = 1;
}

static int	run(t_ctx *c, int argc, char **argv)
{
	while (c->i < argc && parse_flag(argv[c->i], &c->mode, &c->bench))
		c->i++;
	if (c->i < argc)
		parse_args(argc - c->i, argv + c->i, &c->a);
	else
		return (0);
	c->disorder = compute_disorder(c->a);
	if (c->disorder > 0.0)
		execute_sort(&c->a, &c->b, c->mode);
	if (c->bench)
		print_bench(c->mode, c->disorder);
	free_stack(&c->a);
	free_stack(&c->b);
	return (0);
}

int	main(int argc, char **argv)
{
	t_ctx	c;

	init_ctx(&c);
	return (run(&c, argc, argv));
}
