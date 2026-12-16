/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_cap_util.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 20:39:11 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 20:39:30 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

static t_vec	get_cap_centre(t_object *obj, int direction)
{
	return (vec_add(obj->center,
			vec_scale(obj->axis, direction * obj->height / 2.0)));
}

static int	is_within_cap(t_ray ray, t_object *obj, t_vec cap_centre, double t)
{
	t_vec	point;
	t_vec	radial;

	point = vec_add(ray.src, vec_scale(ray.dir, t));
	radial = vec_sub(point, cap_centre);
	return (vec_dot(radial, radial) <= obj->radius * obj->radius + EPSILON);
}

static void	set_cap_surface(int direction, t_surface *surface)
{
	if (direction == 1)
		*surface = SURFACE_CYLINDER_TOP;
	else
		*surface = SURFACE_CYLINDER_BOTTOM;
}

int	hit_cylinder_cap(t_ray ray, t_object *obj, int direction,
	t_cylinder_hit *best)
{
	t_vec	cap_centre;
	double	denominator;
	double	t;

	cap_centre = get_cap_centre(obj, direction);
	denominator = vec_dot(ray.dir, obj->axis);
	if (fabs(denominator) < EPSILON)
		return (0);
	t = vec_dot(vec_sub(cap_centre, ray.src), obj->axis) / denominator;
	if (t <= EPSILON || t >= best->dist
		|| !is_within_cap(ray, obj, cap_centre, t))
		return (0);
	best->dist = t;
	set_cap_surface(direction, &best->surface);
	return (1);
}
