/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hqasqas <hqasqas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 18:02:48 by mel-shdo          #+#    #+#             */
/*   Updated: 2026/02/16 15:40:42 by hqasqas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_tokens(char **tokens)
{
	int	i;

	if (!tokens)
		return ;
	i = 0;
	while (tokens[i])
	{
		free(tokens[i]);
		i++;
	}
	free(tokens);
}

static void	error_exit(t_stack **stack_a, char **tokens)
{
	free_tokens(tokens);
	ft_error(stack_a, NULL);
}

static void	process_arg(char *arg, t_stack **stack_a)
{
	char	**tokens;
	int		j;
	long	nb;

	tokens = ft_split_whitespace(arg);
	if (!tokens)
		ft_error(stack_a, NULL);
	j = 0;
	while (tokens[j])
	{
		if (error_syntax(tokens[j]))
			error_exit(stack_a, tokens);
		nb = ft_atol(tokens[j]);
		if (nb > INT_MAX || nb < INT_MIN)
			error_exit(stack_a, tokens);
		if (error_duplicate(*stack_a, (int)nb))
			error_exit(stack_a, tokens);
		stack_add_back(stack_a, stack_new((int)nb));
		j++;
	}
	free_tokens(tokens);
}

void	parse_args(int argc, char **argv, t_stack **stack_a)
{
	int	i;

	i = 0;
	while (i < argc)
	{
		process_arg(argv[i], stack_a);
		i++;
	}
}
