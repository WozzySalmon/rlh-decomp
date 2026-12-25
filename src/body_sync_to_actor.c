/* body_sync_to_actor 0x1a9468: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the add and copy
 * as file-local inline helpers on pointers, add_vec3 computing all three results before storing, the copy member by
 * member).
 * Puts a body at its frame's position plus its offset (+0xf0) and makes that the
 * start of the update too (verified arithmetic).
 * Its vector steps are file-local inline helpers on pointers (as in body_place_from_actor): the original reads
 * both points through pointer registers, and add_vec3 computes all three results before storing any. */
#include "collision.h"
#include "gameplay.h"

void body_sync_to_actor(Actor *actor)
{
    Body *body = ACTOR_BODY(actor);
    RwV3d p;

    if (!body)
        return;
    add_vec3(&p, &body->frame->pos, &body->from_actor);
    copy_vec3(&body->pos, &p);
    copy_vec3(&body->start, &body->pos);
}
