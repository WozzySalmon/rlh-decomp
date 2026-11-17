/* body_offset_position 0x194198: byte for byte the original's (match_check.py: MATCH, 2026-11-16, adopted).
 * Writes the actor's body position (+0xc0) minus the body's offset from the actor
 * (+0xf0) into `out` and returns `out` (inferred: the return; verified: the arithmetic).
 * Needs the header proposal: include/water.h declares it void; the original moves `out` to v0, so it returns it. */
#include "water.h"

RwV3d *body_offset_position(RwV3d *out, Actor *actor)
{

    Body *body = ACTOR_BODY(actor);
    RwV3d *pos = &body->pos;
    RwV3d *from = &body->from_actor;
    float x, y, z;

    x = pos->x - from->x;
    y = pos->y - from->y;
    z = pos->z - from->z;
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
