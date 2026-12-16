/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jatansil <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:09:35 by jatansil          #+#    #+#             */
/*   Updated: 2026/12/16 19:09:36 by jatansil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mrt.h"

static double	get_diffuse(t_scene *scene, t_hit hit)
{
	t_vec	light_vec;
	double	diffuse;

	if (!vec_normalize(vec_sub(scene->light.pos, hit.hit_vec), &light_vec))
		return (0.0);
	diffuse = fmax(0.0, vec_dot(light_vec, hit.normal_at_hit));
	if (diffuse > 0.0
		&& is_in_shadow(scene, hit.hit_vec, hit.normal_at_hit))
		return (0.0);
	return (diffuse);
}

static t_color	get_ambient(t_scene *scene)
{
	t_color	ambient;

	ambient.r = scene->amb.ratio * scene->amb.color.r;
	ambient.g = scene->amb.ratio * scene->amb.color.g;
	ambient.b = scene->amb.ratio * scene->amb.color.b;
	return (ambient);
}

static t_color	get_direct_light(t_scene *scene, double diffuse)
{
	t_color	light;

	light.r = scene->light.ratio * scene->light.color.r * diffuse;
	light.g = scene->light.ratio * scene->light.color.g * diffuse;
	light.b = scene->light.ratio * scene->light.color.b * diffuse;
	return (light);
}

t_color	shade(t_scene *scene, t_hit hit)
{
	t_color	ambient;
	t_color	light;
	t_color	result;

	ambient = get_ambient(scene);
	light = get_direct_light(scene, get_diffuse(scene, hit));
	result.r = (ambient.r + light.r) * hit.color.r;
	result.g = (ambient.g + light.g) * hit.color.g;
	result.b = (ambient.b + light.b) * hit.color.b;
	return (result);
}
