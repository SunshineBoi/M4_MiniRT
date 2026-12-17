/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:30:30 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 20:49:41 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

int	hit_object(t_ray ray, t_object *obj, double *t_hit, t_surface *surface)
{
	*surface = SURFACE_DEFAULT;
	if (obj->type == SPHERE)
		return (hit_sphere(ray, obj, t_hit));
	else if (obj->type == PLANE)
		return (hit_plane(ray, obj, t_hit));
	else if (obj->type == CYLINDER)
		return (hit_cylinder(ray, obj, t_hit, surface));
	return (0);
}

t_vec	normal_at_hit_obj(t_object *obj, t_vec hit_vec, t_surface surface)
{
	if (obj->type == SPHERE)
		return (hit_sphere_normal(hit_vec, obj));
	else if (obj->type == PLANE)
		return (obj->axis);
	else if (obj->type == CYLINDER)
		return (hit_cylinder_normal(obj, hit_vec, surface));
	return (v(0, 0, 0));
}

/* this normal vector has to face the camera, it represents the surface we
looking when dot product against light source, a negative value means the 
surface we looking at is not receiving light from light source */
static int	update_nearest_hit(t_ray ray, t_object *obj, t_hit *hit,
		t_surface *best_surface)
{
	double		curr_dist;
	t_surface	curr_surface;

	if (!hit_object(ray, obj, &curr_dist, &curr_surface))
		return (0);
	if (curr_dist < hit->dist_to_hit)
	{
		hit->dist_to_hit = curr_dist;
		*best_surface = curr_surface;
		hit->color = obj->color;
		return (1);
	}
	return (0);
}

static void	set_hit_details(t_ray ray, t_object *best,
		t_hit *hit, t_surface surface)
{
	hit->hit_vec = vec_add(ray.src,
			vec_scale(ray.dir, hit->dist_to_hit));
	hit->normal_at_hit = normal_at_hit_obj(best,
			hit->hit_vec, surface);
	if (vec_dot(ray.dir, hit->normal_at_hit) > 0)
		hit->normal_at_hit = vec_scale(hit->normal_at_hit, -1);
}

int	find_nearest_hit(t_ray ray, t_scene *scene, t_hit *hit)
{
	t_object	*curr_obj;
	t_object	*best;
	t_surface	best_surface;

	best = NULL;
	hit->dist_to_hit = INFINITY;
	curr_obj = scene->obj;
	while (curr_obj)
	{
		if (update_nearest_hit(ray, curr_obj, hit, &best_surface))
			best = curr_obj;
		curr_obj = curr_obj->next;
	}
	if (!best)
		return (0);
	set_hit_details(ray, best, hit, best_surface);
	return (1);
}
