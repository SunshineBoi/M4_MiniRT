/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow_render.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:41:35 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 19:41:37 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

#define SHADOW_BIAS 1e-4

static int	has_blocker(t_scene *scene, t_ray ray, double light_dist)
{
	t_object	*obj;
	double		t_hit;
	t_surface	surface;

	obj = scene->obj;
	while (obj)
	{
		if (hit_object(ray, obj, &t_hit, &surface)
			&& t_hit > SHADOW_BIAS
			&& t_hit < light_dist - SHADOW_BIAS)
			return (1);
		obj = obj->next;
	}
	return (0);
}

int	is_in_shadow(t_scene *scene, t_vec hit_point, t_vec normal)
{
	t_vec	to_light;
	t_ray	shadow_ray;
	double	light_dist;

	shadow_ray.src = vec_add(hit_point, vec_scale(normal, SHADOW_BIAS));
	to_light = vec_sub(scene->light.pos, shadow_ray.src);
	light_dist = vec_length(to_light);
	if (light_dist <= SHADOW_BIAS
		|| !vec_normalize(to_light, &shadow_ray.dir))
		return (0);
	return (has_blocker(scene, shadow_ray, light_dist));
}
