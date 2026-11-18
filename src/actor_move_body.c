/* actor_move_body 0x1941e0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the three sums
 * are read from the from_actor pointer into x, y, z locals in that order, written to a local vector p, and copied
 * out one field at a time through a pos pointer).
 * Puts the actor's body (+0xc0) at `to` plus the
 * body's offset from the actor (+0xf0) and flags the actor moved
 * (inferred). */
#include "path.h"

void actor_move_body(Actor *actor, RwV3d *to)
{
    Body *body = ACTOR_BODY(actor);
    RwV3d *from = &body->from_actor;
    RwV3d *pos = &body->pos;
    RwV3d p;
    float fx = from->x;
    float fy = from->y;
    float fz = from->z;

    p.x = to->x + fx;
    p.y = to->y + fy;
    p.z = to->z + fz;
    actor->flags |= ACTOR_MOVED;
    pos->x = p.x;
    pos->y = p.y;
    pos->z = p.z;
}
