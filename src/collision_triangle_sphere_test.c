/* collision_triangle_sphere_test 0x1aa418: sphere against a prepared triangle: the face plane band, then each
 * edge's outside region; writes the contact normal and depth. */
#include "collision.h"
#include "maths.h"

int collision_triangle_sphere_test(SphereTestTriangle *tri, SpherePush *sphere, RwV3d *out_normal, float *out_depth)
{
    RwV3d d[3];
    float plane, ad;
    int i, j, k, inside;
    float radius = sphere->radius;

    d[0].x = sphere->centre.x - tri->corner[0].v.x;
    d[0].y = sphere->centre.y - tri->corner[0].v.y;
    d[0].z = sphere->centre.z - tri->corner[0].v.z;
    plane = d[0].x * tri->normal.v.x + d[0].y * tri->normal.v.y + d[0].z * tri->normal.v.z;
    ad = plane;
    if (!(0.0f <= plane))
        ad = -plane;
    if (radius < ad)
        return 0;
    for (k = 1; k < 3; k++) {
        d[k].x = sphere->centre.x - tri->corner[k].v.x;
        d[k].y = sphere->centre.y - tri->corner[k].v.y;
        d[k].z = sphere->centre.z - tri->corner[k].v.z;
    }
    inside = 0;
    j = 2;
    for (i = 0; i < 3; i++) {
        if (d[i].x * tri->edge_normal[i].v.x + d[i].y * tri->edge_normal[i].v.y + d[i].z * tri->edge_normal[i].v.z < 0.0f) {
            RwV3d e, r;
            float along, t, dist2, len;
            e.x = tri->corner[i].v.x - tri->corner[j].v.x;
            e.y = tri->corner[i].v.y - tri->corner[j].v.y;
            e.z = tri->corner[i].v.z - tri->corner[j].v.z;
            along = d[j].x * e.x + d[j].y * e.y + d[j].z * e.z;
            if (0.0f <= along && 0.0f <= -(d[i].x * e.x + d[i].y * e.y + d[i].z * e.z)) {
                t = along / (e.x * e.x + e.y * e.y + e.z * e.z);
                r.x = d[j].x - t * e.x;
                r.y = d[j].y - t * e.y;
                r.z = d[j].z - t * e.z;
                dist2 = r.x * r.x + r.y * r.y + r.z * r.z;
                if (dist2 <= radius * radius && 1e-05f < dist2) {
                    len = vu0_sqrt(dist2);
                    t = 1.0f / len;
                    out_normal->x = t * r.x;
                    out_normal->y = t * r.y;
                    out_normal->z = t * r.z;
                    *out_depth = radius - len;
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
        float sign = -1.0f;
        if (0.0f <= plane)
            sign = 1.0f;
        out_normal->x = sign * tri->normal.v.x;
        out_normal->y = sign * tri->normal.v.y;
        out_normal->z = sign * tri->normal.v.z;
        if (!(0.0f <= plane))
            plane = -plane;
        *out_depth = radius - plane;
        return 1;
    } else {
        float best, dd, len, t;
        int bi = 0;
        best = d[0].x * d[0].x + d[0].y * d[0].y + d[0].z * d[0].z;
        for (k = 1; k < 3; k++) {
            dd = d[k].x * d[k].x + d[k].y * d[k].y + d[k].z * d[k].z;
            if (dd < best) {
                best = dd;
                bi = k;
            }
        }
        if (best <= radius * radius && 1e-05f < best) {
            len = vu0_sqrt(best);
            t = 1.0f / len;
            out_normal->x = t * d[bi].x;
            out_normal->y = t * d[bi].y;
            out_normal->z = t * d[bi].z;
            *out_depth = radius - len;
            return 1;
        }
        return 0;
    }
}
