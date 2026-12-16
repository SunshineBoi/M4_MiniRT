/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_side_util.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 20:39:55 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 20:39:57 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

static int	is_within_cylinder_height(t_vec point, t_object *obj)
{
	t_vec	centre_to_hit;
	double	height_pos;
	double	half_height;

	centre_to_hit = vec_sub(point, obj->center);
	height_pos = vec_dot(centre_to_hit, obj->axis);
	half_height = obj->height / 2;
	return (height_pos >= -half_height - EPSILON
		&& height_pos <= half_height + EPSILON);
}

static int	is_valid_side_hit(t_ray ray, t_object *obj, double t)
{
	t_vec	point;

	point = vec_add(ray.src, vec_scale(ray.dir, t));
	return (is_within_cylinder_height(point, obj));
}

static void	get_side_vectors(t_ray ray, t_object *obj, t_vec *d_perp,
	t_vec *oc_perp)
{
	t_vec	oc;

	oc = vec_sub(ray.src, obj->center);
	*d_perp = vec_sub(ray.dir,
			vec_scale(obj->axis, vec_dot(ray.dir, obj->axis)));
	*oc_perp = vec_sub(oc,
			vec_scale(obj->axis, vec_dot(oc, obj->axis)));
}

static int	get_side_roots(t_vec d_perp, t_vec oc_perp, double radius,
	double roots[2])
{
	double	a;
	double	b;
	double	c;
	double	discriminant;

	a = vec_dot(d_perp, d_perp);
	if (a < EPSILON)
		return (0);
	b = 2.0 * vec_dot(d_perp, oc_perp);
	c = vec_dot(oc_perp, oc_perp) - radius * radius;
	discriminant = b * b - 4.0 * a * c;
	if (discriminant < 0.0)
		return (0);
	roots[0] = (-b - sqrt(discriminant)) / (2.0 * a);
	roots[1] = (-b + sqrt(discriminant)) / (2.0 * a);
	return (1);
}

int	hit_cylinder_side(t_ray ray, t_object *obj, t_cylinder_hit *best)
{
	t_vec	d_perp;
	t_vec	oc_perp;
	double	roots[2];
	double	t;
	int		i;

	get_side_vectors(ray, obj, &d_perp, &oc_perp);
	if (!get_side_roots(d_perp, oc_perp, obj->radius, roots))
		return (0);
	i = 0;
	while (i < 2)
	{
		t = roots[i];
		if (t > EPSILON && t < best->dist && is_valid_side_hit(ray, obj, t))
		{
			best->dist = t;
			best->surface = SURFACE_CYLINDER_SIDE;
		}
		i++;
	}
	return (best->surface == SURFACE_CYLINDER_SIDE);
}
