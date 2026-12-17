#include "test.h"

/* Cylinder: centre 0,0,20, axis 0,1,0, radius 5, height 20. */
static t_object	test_cy(void)
{
	t_object	cy;

	cy.type = CYLINDER;
	cy.center = v(0, 0, 20);
	cy.axis = v(0, 1, 0);
	cy.radius = 5;
	cy.height = 20;
	cy.color = (t_color){0, 1, 0};
	cy.next = NULL;
	return (cy);
}

static t_ray	test_ray(t_vec src, t_vec dir)
{
	t_ray	ray;

	ray.src = src;
	ray.dir = dir;
	return (ray);
}

/*
** Runs hit_cylinder and hit_cylinder_normal, then checks t, the surface
** and the outward normal.
*/
static void	check_hit(const char *label, t_object cy, t_ray ray,
	double want_t, t_surface want_surface, t_vec want_normal)
{
	char		name[80];
	double		t;
	t_surface	surface;
	t_vec		point;

	t = -1;
	snprintf(name, sizeof(name), "%s: return value", label);
	check_int(name, hit_cylinder(ray, &cy, &t, &surface), 1);
	snprintf(name, sizeof(name), "%s: t", label);
	check_double(name, t, want_t, TOL_EXACT);
	snprintf(name, sizeof(name), "%s: surface", label);
	check_int(name, surface, want_surface);
	point = vec_add(ray.src, vec_scale(ray.dir, t));
	snprintf(name, sizeof(name), "%s: normal", label);
	check_vec(name, hit_cylinder_normal(&cy, point, surface),
		want_normal, TOL_EXACT);
}

static void	check_miss(const char *label, t_object cy, t_ray ray)
{
	double		t;
	t_surface	surface;

	check_int(label, hit_cylinder(ray, &cy, &t, &surface), 0);
}

/*
** The ray starts outside the cylinder. The side is at distance 5 from the
** axis, and the caps are at y = 10 and y = -10.
** 1. Side: the ray along +z goes 20 to the axis, minus 5. t = 15.
** 2. Top cap: the ray starts at y = 50 and goes down. t = 50 - 10 = 40.
** 3. Bottom cap: the same from y = -50. The normal is 0,-1,0.
** 4. Over the edge: the ray starts above the top and goes down at a slope.
**    The infinite side gives z = 15 at y = 12.5, which is too high.
**    The top cap wins at y = 10, z = 17.5. This checks the height test.
*/
static void	test_outside(void)
{
	double	len;

	// 1
	check_hit("side", test_cy(), test_ray(v(0, 0, 0), v(0, 0, 1)),
		15, SURFACE_CYLINDER_SIDE, v(0, 0, -1));
	// 2
	check_hit("top cap", test_cy(), test_ray(v(0, 50, 20), v(0, -1, 0)),
		40, SURFACE_CYLINDER_TOP, v(0, 1, 0));
	// 3
	check_hit("bottom cap", test_cy(), test_ray(v(0, -50, 20), v(0, 1, 0)),
		40, SURFACE_CYLINDER_BOTTOM, v(0, -1, 0));
	// 4
	len = sqrt(2);
	check_hit("over the edge onto the cap", test_cy(),
		test_ray(v(0, 27.5, 0), v(0, -1 / len, 1 / len)),
		17.5 * len, SURFACE_CYLINDER_TOP, v(0, 1, 0));
}

/*
** 1. Above: the ray passes at y = 11, over the top cap at y = 10.
** 2. Beside: the ray passes at x = 6, and the radius is 5.
** 3. Along the axis, outside: the ray is parallel to the side and 6 from
**    the axis. It hits no side and no cap.
** 4. Behind: the cylinder is at +z and the ray goes to -z.
*/
static void	test_misses(void)
{
	check_miss("above", test_cy(), test_ray(v(0, 11, 0), v(0, 0, 1)));
	check_miss("beside", test_cy(), test_ray(v(6, 0, 0), v(0, 0, 1)));
	check_miss("along the axis, outside", test_cy(),
		test_ray(v(6, 50, 20), v(0, -1, 0)));
	check_miss("behind", test_cy(), test_ray(v(0, 0, 0), v(0, 0, -1)));
}

/*
** The ray starts at the centre of the cylinder. The near root is behind
** the camera, so the far root must win. The normals here point outward.
** find_nearest_hit flips them toward the ray.
** 1. Sideways: the inner wall is at t = 5, the radius.
** 2. Up: the top cap is at t = 10, half of the height.
*/
static void	test_inside(void)
{
	check_hit("inside, sideways", test_cy(),
		test_ray(v(0, 0, 20), v(0, 0, 1)),
		5, SURFACE_CYLINDER_SIDE, v(0, 0, 1));
	check_hit("inside, up", test_cy(),
		test_ray(v(0, 0, 20), v(0, 1, 0)),
		10, SURFACE_CYLINDER_TOP, v(0, 1, 0));
}

/*
** The axis is 0,0.6,0.8, so the cylinder leans.
** 1. The ray comes from outside along the axis, and hits the top cap.
**    The start is 50 from the centre, the cap is 10 from it. t = 40.
** 2. The ray comes from outside at a right angle to the axis, and hits
**    the side. The start is 50 from the centre, the side is 5. t = 45.
*/
static void	test_tilted(void)
{
	t_object	cy;

	cy = test_cy();
	cy.axis = v(0, 0.6, 0.8);
	// 1
	check_hit("tilted, top cap", cy,
		test_ray(v(0, 30, 60), v(0, -0.6, -0.8)),
		40, SURFACE_CYLINDER_TOP, v(0, 0.6, 0.8));
	// 2
	check_hit("tilted, side", cy,
		test_ray(v(0, 40, -10), v(0, -0.8, 0.6)),
		45, SURFACE_CYLINDER_SIDE, v(0, 0.8, -0.6));
}

/*
** Checks the cylinder through find_nearest_hit, with the camera at the
** centre. The outward normal is 0,0,1. It must come back as 0,0,-1,
** because the normal must face the ray.
*/
static void	test_flip(void)
{
	t_scene		scene;
	t_object	cy;
	t_hit		hit;

	cy = test_cy();
	scene.obj = &cy;
	check_int("flip: return value",
		find_nearest_hit(test_ray(v(0, 0, 20), v(0, 0, 1)), &scene, &hit), 1);
	check_vec("flip: normal", hit.normal_at_hit, v(0, 0, -1), TOL_EXACT);
}

int	main(void)
{
	test_outside();
	test_misses();
	test_inside();
	test_tilted();
	test_flip();
	return (test_summary("test_cylinder"));
}
