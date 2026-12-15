#include "mrt.h"

static int is_within_cylinder_height(t_vec point, t_object *obj)
{
    t_vec    centre_to_hit;
    double   height_pos;
    double   half_height;

    centre_to_hit = vec_sub(point, obj->center);
    height_pos = vec_dot(centre_to_hit, obj->axis);
    half_height = obj->height / 2;
    return (height_pos >= -half_height - EPSILON
        && height_pos <= half_height + EPSILON);
}

static int hit_cylinder_side(t_ray ray, t_object *obj,
        double *best_t, t_surface *surface)
{
    t_vec    oc;
    t_vec    d_perp;
    t_vec    oc_perp;
    double   a;
    double   b;
    double   c;
    double   discriminant;
    double   roots[2];
    double   t;
    t_vec    point;
    int      i;

    oc = vec_sub(ray.src, obj->center);
    d_perp = vec_sub(ray.dir,
            vec_scale(obj->axis, vec_dot(ray.dir, obj->axis)));
    oc_perp = vec_sub(oc,
            vec_scale(obj->axis, vec_dot(oc, obj->axis)));
    a = vec_dot(d_perp, d_perp);
    if (a < EPSILON)
        return (0);
    b = 2.0 * vec_dot(d_perp, oc_perp);
    c = vec_dot(oc_perp, oc_perp)
        - (obj->radius) * (obj->radius);
    discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0)
        return (0);
    roots[0] = (-b - sqrt(discriminant)) / (2.0 * a);
    roots[1] = (-b + sqrt(discriminant)) / (2.0 * a);
    i = 0;
    while (i < 2)
    {
        t = roots[i];
        if (t > EPSILON && t < *best_t)
        {
            point = vec_add(ray.src, vec_scale(ray.dir, t));
            if (is_within_cylinder_height(point, obj))
            {
                *best_t = t;
                *surface = SURFACE_CYLINDER_SIDE;
            }
        }
        i++;
    }
    return (*surface == SURFACE_CYLINDER_SIDE);
}

static int hit_cylinder_cap(t_ray ray, t_object *obj,
        int direction, double *best_t, t_surface *surface)
{
    t_vec    cap_centre;
    t_vec    point;
    t_vec    radial;
    double   denominator;
    double   t;
    double   radius;

    cap_centre = vec_add(obj->center,
            vec_scale(obj->axis, direction * obj->height / 2.0));
    denominator = vec_dot(ray.dir, obj->axis);
    if (fabs(denominator) < EPSILON)
        return (0);
    t = vec_dot(vec_sub(cap_centre, ray.src), obj->axis)
        / denominator;
    if (t <= EPSILON || t >= *best_t)
        return (0);
    point = vec_add(ray.src, vec_scale(ray.dir, t));
    radial = vec_sub(point, cap_centre);
    radius = obj->radius;
    if (vec_dot(radial, radial) <= radius * radius + EPSILON)
    {
        *best_t = t;
        if (direction == 1)
            *surface = SURFACE_CYLINDER_TOP;
        else
            *surface = SURFACE_CYLINDER_BOTTOM;
        return (1);
    }
    return (0);
}

int hit_cylinder(t_ray ray, t_object *obj,
        double *t_hit, t_surface *surface)
{
    double best_t;

    best_t = INFINITY;
    *surface = SURFACE_DEFAULT;
    hit_cylinder_side(ray, obj, &best_t, surface);
    hit_cylinder_cap(ray, obj, 1, &best_t, surface);
    hit_cylinder_cap(ray, obj, -1, &best_t, surface);
    if (best_t == INFINITY)
        return (0);
    *t_hit = best_t;
    return (1);
}

t_vec hit_cylinder_normal(t_object *obj, t_vec hit_vec, t_surface surface)
{
    t_vec    centre_to_hit;
    t_vec    axis_point;
    t_vec    normal;

    if (surface == SURFACE_CYLINDER_TOP)
        return (obj->axis);
    if (surface == SURFACE_CYLINDER_BOTTOM)
        return (vec_scale(obj->axis, -1.0));
    centre_to_hit = vec_sub(hit_vec, obj->center);
    axis_point = vec_add(obj->center,
            vec_scale(obj->axis,
                vec_dot(centre_to_hit, obj->axis)));
    normal = vec_sub(hit_vec, axis_point);
    vec_normalize(normal, &normal);
    return (normal);
}