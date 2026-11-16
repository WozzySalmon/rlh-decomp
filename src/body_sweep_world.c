/* body_sweep_world 0x1a6188: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the body's
 * difference is computed as three floats and stored after (vec_sub), the copies are inlined helpers (x off the
 * body, y and z off a pointer), __builtin_fabsf, d.x in its own float, and the actor read as b->actor each time).
 * Finishes a body's move. Kind 5 (the player) with a post callback and flags2 bit 8 clear: if the line from the
 * update's start to the body's end (or back) meets the hull, the body goes back to its start and the actor to its
 * last position (flagged moved). Otherwise the actor moves by pos - ref_pos (flagged moved) when any component
 * exceeds 1e-6; the start becomes pos (verified). */
#include "collision.h"
#include "actor_kind.h"

/* The three-component copy and difference, inlined as the original has them (pointer arguments give its address
 * registers: x off the body, y and z off a pointer). The difference computes all three values first and stores
 * them after: stores in between would keep the later loads (through pointers) behind them in the schedule. */
static __inline__ void vec_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void vec_sub(RwV3d *out, RwV3d *a, RwV3d *b)
{
    float tx = a->x - b->x;
    float ty = a->y - b->y;
    float tz = a->z - b->z;
    out->x = tx;
    out->y = ty;
    out->z = tz;
}

void body_sweep_world(Body *b)
{
    Actor *actor;
    RwV3d d, saved;
    float dx;    /* d.x kept in its own float: the original reloads it from d into a saved float register */
    RwV3d *p;    /* the actor's position, for the y and z sums */

    vec_sub(&d, &b->pos, &b->ref_pos);
    actor = b->actor;
    if (actor->kind == KIND_PLAYER && !(actor->flags2 & 8) && ((Body *)actor->body)->post_cb) {
        vec_copy(&saved, &b->start);
        if (collision_line_hits_world(world_sections[WORLD_BASE].world, &saved, &b->pos)
            || collision_line_hits_world(world_sections[WORLD_BASE].world, &b->pos, &saved)) {
            vec_copy(&b->pos, &b->start);
            b->actor->flags |= ACTOR_MOVED;
            vec_copy(&b->actor->pos, &b->actor->last_pos);
            return;
        }
    }
    dx = d.x;
    if ((double)__builtin_fabsf(dx) > 1e-6 || (double)__builtin_fabsf(d.y) > 1e-6 || (double)__builtin_fabsf(d.z) > 1e-6) {
        b->actor->flags |= ACTOR_MOVED;
        b->actor->pos.x = b->actor->pos.x + dx;
        p = &b->actor->pos;
        p->y = p->y + d.y;
        p->z = p->z + d.z;
    }
    vec_copy(&b->start, &b->pos);
}
