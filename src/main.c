/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:59:38 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 18:59:42 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

int	main(int ac, char **av)
{
	if (ac != 2)
		return (p_err("miniRT: wrong argument count"), EXIT_FAILURE);
	return (minirt(av[1]));
}
