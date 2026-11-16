/* actor_distance 0x1921e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, three named float
 * differences copied into the local d, as the original computes them).
 * The distance between two actors' positions
 * (an attached actor's through its parent), squared on the FPU and rooted
 * on VU0 (verified). */
#include "attach.h"

float actor_distance(Actor *a, Actor *b)
{
    RwV3d *pa = a->attach ? actor_target_position(a->attach) : &a->pos;
    RwV3d *pb = b->attach ? actor_target_position(b->attach) : &b->pos;
    RwV3d d;
    float dx = pa->x - pb->x;
    float dy = pa->y - pb->y;
    float dz = pa->z - pb->z;

    d.x = dx;
    d.y = dy;
    d.z = dz;
    return vu0_sqrt(dx * dx + dy * dy + dz * dz);
}
