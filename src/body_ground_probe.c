/* body_ground_probe 0x1a6a58: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the two
 * vector bases are locals (p = &b->pos, o = &b->from_actor) read for y and z, as the original keeps them in
 * v0/v1).
 * Puts the body on the ground a cast 3 down finds (from 1 above its position less its offset); skipped, and the
 * flag at +0x150 cleared, when that flag was set (verified). */
#include "collision.h"

void body_ground_probe(Body *b)
{
    RwV3d from;
    float ground[4];
    RwV3d *p, *o;

    if (b->ground_snapped) {
        b->ground_snapped = 0;
        return;
    }
    p = &b->pos;
    o = &b->from_actor;
    from.y = p->y - o->y;
    from.z = p->z - o->z;
    from.x = b->pos.x - b->from_actor.x;
    from.y = from.y + 1.0f;
    if (collision_probe_down(&from, ground, 3.0f) == 1)
        b->pos.y = ground[0] + b->from_actor.y;
}
