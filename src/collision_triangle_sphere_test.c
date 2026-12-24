/* collision_triangle_sphere_test 0x1aa418: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since
 * the sphere's centre is kept in locals, the array of corners is filled through pointers, and one variable is the
 * distance from the plane and then from the nearest corner).
 * Sphere against a prepared triangle: the face plane band, then each edge's
 * outside region; writes the contact normal and depth. */
#include "collision.h"
#include "maths.h"

static __inline__ void vector_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void vector_subtract(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void vector_times(RwV3d *o, float s, RwV3d *v)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ float vector_dot(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float absolute(float x)
{
    if (x >= 0.0f)
        return x;
    return -x;
}

/* The way from the corner *v to the sphere's centre. */
static __inline__ void from_centre(RwV3d *o, float x, float y, float z, RwV3d *v)
{
    float dx = x - v->x;
    float dy = y - v->y;
    float dz = z - v->z;

    o->x = dx;
    o->y = dy;
    o->z = dz;
}

int collision_triangle_sphere_test(SphereTestTriangle *tri, SpherePush *sphere, RwV3d *out_normal, float *out_depth)
{
    RwV3d first;
    RwV3d v;
    PaddedV3 d[3];
    float distance;       /* from the plane; at the end, from the nearest corner */
    float x;
    float y;
    float z;
    RwV3d *p;
    RwV3d *q;
    int inside;
    int i;
    int j;

    x = sphere->centre.x;
    y = sphere->centre.y;
    z = sphere->centre.z;
    from_centre(&v, x, y, z, &tri->corner[0].v);
    vector_copy(&first, &v);
    distance = vector_dot(&first, &tri->normal.v);
    if (absolute(distance) > sphere->radius)
        return 0;
    p = &d[0].v;
    vector_copy(p, &first);
    q = &d[1].v;
    from_centre(q, x, y, z, &tri->corner[1].v);
    q = &d[2].v;
    from_centre(q, x, y, z, &tri->corner[2].v);

    inside = 0;
    j = 2;
    for (i = 0; i < 3; i++) {
        if (vector_dot(&d[i].v, &tri->edge_normal[i].v) < 0.0f) {
            float along;

            vector_subtract(&v, &tri->corner[i].v, &tri->corner[j].v);
            along = vector_dot(&d[j].v, &v);
            if (along >= 0.0f && -vector_dot(&d[i].v, &v) >= 0.0f) {
                RwV3d away;
                RwV3d part;
                float gap;

                along /= vector_dot(&v, &v);
                vector_times(&part, along, &v);
                vector_subtract(&away, &d[j].v, &part);
                gap = vector_dot(&away, &away);
                if (gap <= sphere->radius * sphere->radius && gap > 1e-05f) {
                    gap = vu0_sqrt(gap);
                    vector_times(&part, 1.0f / gap, &away);
                    vector_copy(out_normal, &part);
                    *out_depth = sphere->radius - gap;
                    return 1;
                }
                return 0;
            }
        } else {
            inside++;
        }
        j = i;
    }
    if (inside == 3) {
        float sign = distance >= 0.0f ? 1.0f : -1.0f;

        vector_times(&v, sign, &tri->normal.v);
        vector_copy(out_normal, &v);
        *out_depth = sphere->radius - absolute(distance);
        return 1;
    } else {
        distance = vector_dot(&d[0].v, &d[0].v);
        j = 0;
        for (i = 1; i < 3; i++) {
            float other = vector_dot(&d[i].v, &d[i].v);

            if (other < distance) {
                distance = other;
                j = i;
            }
        }
        if (distance <= sphere->radius * sphere->radius && distance > 1e-05f) {
            distance = vu0_sqrt(distance);
            vector_times(&v, 1.0f / distance, &d[j].v);
            vector_copy(out_normal, &v);
            *out_depth = sphere->radius - distance;
            return 1;
        }
        return 0;
    }
}
