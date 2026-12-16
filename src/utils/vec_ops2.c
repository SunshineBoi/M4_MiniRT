/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:57:03 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 19:58:39 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

t_vec	v(double x, double y, double z)
{
	t_vec	new;

	new.x = x;
	new.y = y;
	new.z = z;
	return (new);
}

double	vec_length(t_vec v)
{
	double	res;

	res = (v.x * v.x) + (v.y * v.y) + (v.z * v.z);
	return (sqrt(res));
}

/* Checking with EPSILOn to handle NaN value where it gives false no matter the
 comparison */
int	vec_normalize(t_vec v, t_vec *out)
{
	double	l;

	l = vec_length(v);
	if (!(l > EPSILON))
		return (0);
	out->x = v.x / l;
	out->y = v.y / l;
	out->z = v.z / l;
	return (1);
}
