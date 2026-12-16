#include "mrt.h"

typedef struct s_cylinder_hit
{
	double		dist;
	t_surface	surface;
} t_cylinder_hit;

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

static int	is_valid_side_hit(t_ray ray, t_object *obj, double t)
{
	t_vec	point;

	point = vec_add(ray.src, vec_scale(ray.dir, t));
	return (is_within_cylinder_height(point, obj));
}

static int	hit_cylinder_side(t_ray ray, t_object *obj, t_cylinder_hit *best)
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

static int	hit_cylinder_cap(t_ray ray, t_object *obj, int direction,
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
