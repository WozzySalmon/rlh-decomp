/* tangent_points_to_circle_xz 0x1b9818: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the
 * distance is one of maths.h's inline VU0 helpers, with their volatile scratch buffer).
 * Given a point P (from), a circle's centre Q (centre) and its radius: when P is farther
 * than the radius from Q, writes the two tangent points of the circle seen from P (on the ground plane, x and z; the height interpolated
 * from the line) to out_a and out_b and returns 1, else returns 0 (verified from the disassembly; the port's notes). The distances are
 * taken on VU0 like vu0_distance and vu0_sqrt (inferred). */
#include "ammo.h"
#include "maths.h"

int tangent_points_to_circle_xz(RwV3d *from, RwV3d *centre, RwV3d *out_a, RwV3d *out_b, float radius)
{
    RwV3d mid;
    RwV3d p;
    RwV3d d;
    float half, dist, k, h, t;
    float cz = centre->z, cy = centre->y, cx = centre->x;

    mid.x = (from->x + cx) * 0.5f;
    mid.y = (from->y + cy) * 0.5f;
    mid.z = (from->z + cz) * 0.5f;
    p.x = mid.x; p.y = mid.y; p.z = mid.z;
    d.x = cx; d.y = cy; d.z = cz;
    half = vec3_distance_inline(&p, &d);
    dist = half + half;
    if (dist <= radius)
        return 0;
    k = (dist * half - radius * radius) / dist;
    h = vu0_sqrt(half * half - k * k);
    t = k / half;
    p.x = mid.x + t * (cx - mid.x);
    p.y = mid.y + t * (cy - mid.y);
    p.z = mid.z + t * (cz - mid.z);
    d.x = h / half * (cz - mid.z);
    d.y = 0;
    d.z = -h / half * (cx - mid.x);
    {
        RwV3d b;   /* the original keeps a copy of the second point in a local (the slot the VU0 input held),
                    * and stores out_b from it; nothing reads the copy afterwards (verified stores; purpose open) */

        out_a->y = p.y + d.y;
        out_a->x = p.x + d.x;
        out_a->z = p.z + d.z;
        b.x = p.x - d.x;
        b.y = p.y - d.y;
        b.z = p.z - d.z;
        out_b->y = b.y;
        out_b->z = b.z;
        out_b->x = b.x;
    }
    return 1;
}
