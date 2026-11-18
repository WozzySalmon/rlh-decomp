/* body_sync_to_actor 0x1a9468: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the add and copy
 * as file-local inline helpers on pointers, v3_add computing all three results before storing, the copy member by
 * member).
 * Puts a body at its frame's position plus its offset (+0xf0) and makes that the
 * start of the update too (verified arithmetic).
 * Its vector steps are file-local inline helpers on pointers (as in body_place_from_actor): the original reads
 * both points through pointer registers, and v3_add computes all three results before storing any. */
#include "collision.h"
#include "gameplay.h"

static __inline__ void v3_add(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x, y = a->y + b->y, z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void v3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void body_sync_to_actor(Actor *actor)
{
    Body *body = ACTOR_BODY(actor);
    RwV3d p;

    if (!body)
        return;
    v3_add(&p, &body->frame->pos, &body->from_actor);
    v3_copy(&body->pos, &p);
    v3_copy(&body->start, &body->pos);
}
