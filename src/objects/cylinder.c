/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:16:01 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 20:36:57 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

int	hit_cylinder(t_ray ray, t_object *obj, double *t_hit,
	t_surface *surface)
{
	t_cylinder_hit	best;

	best.dist = INFINITY;
	best.surface = SURFACE_DEFAULT;
	*surface = SURFACE_DEFAULT;
	hit_cylinder_side(ray, obj, &best);
	hit_cylinder_cap(ray, obj, 1, &best);
	hit_cylinder_cap(ray, obj, -1, &best);
	if (best.dist == INFINITY)
		return (0);
	*t_hit = best.dist;
	*surface = best.surface;
	return (1);
}

t_vec	hit_cylinder_normal(t_object *obj, t_vec hit_vec, t_surface surface)
{
	t_vec	centre_to_hit;
	t_vec	axis_point;
	t_vec	normal;

	if (surface == SURFACE_CYLINDER_TOP)
		return (obj->axis);
	if (surface == SURFACE_CYLINDER_BOTTOM)
		return (vec_scale(obj->axis, -1.0));
	centre_to_hit = vec_sub(hit_vec, obj->center);
	axis_point = vec_add(obj->center,
			vec_scale(obj->axis, vec_dot(centre_to_hit, obj->axis)));
	normal = vec_sub(hit_vec, axis_point);
	vec_normalize(normal, &normal);
	return (normal);
}
