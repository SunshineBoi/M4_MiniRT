/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:10:42 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 20:09:16 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

/* 
1. compute denominator
dy is change in y for every unit of ray movement in D direction 

2. compute numerator
y is the shortest distance from source to plane
sign just tells which side of plane the camera is at.

3. compute distance from source to hit point
positive means within sight, and negative is not.
*/
int	hit_plane(t_ray ray, t_object *obj, double *t_hit)
{
	double	y;
	double	dy;

	dy = vec_dot(ray.dir, obj->axis);
	if (fabs(dy) < EPSILON)
		return (0);
	y = vec_dot(vec_sub(obj->center, ray.src), obj->axis);
	if (y / dy <= EPSILON)
		return (0);
	*t_hit = y / dy;
	return (1);
}
