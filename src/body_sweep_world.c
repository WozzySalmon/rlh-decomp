/* body_sweep_world 0x1a6188: finishes a body's move. Kind 5 (the player) with a post callback and flags2 bit 8 clear: if the line from the update's start to the body's end (or back) meets the hull, the body goes back to its start and the actor to its last position (flagged moved). Otherwise the actor moves by pos - ref_pos (flagged moved) when any component exceeds 1e-6; the start becomes pos (verified). */
#include "collision.h"

static float fabs_f(float x)
{
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

void body_sweep_world(Body *b)
{
    Actor *actor;
    RwV3d d, saved;

    d.x = b->pos.x - b->ref_pos.x;
    d.y = b->pos.y - b->ref_pos.y;
    d.z = b->pos.z - b->ref_pos.z;
    actor = b->actor;
    if (actor->kind == 5 && !(actor->flags2 & 8) && ((Body *)actor->body)->post_cb) {
        saved = b->start;
        if (collision_line_hits_world(world_sections[WORLD_BASE].world, &saved, &b->pos)
            || collision_line_hits_world(world_sections[WORLD_BASE].world, &b->pos, &saved)) {
            b->pos.x = b->start.x;
            b->pos.y = b->start.y;
            b->pos.z = b->start.z;
            actor = b->actor;
            actor->flags |= ACTOR_MOVED;
            actor->pos = actor->last_pos;
            return;
        }
    }
    if ((double)fabs_f(d.x) > 1e-6 || (double)fabs_f(d.y) > 1e-6 || (double)fabs_f(d.z) > 1e-6) {
        actor = b->actor;
        actor->flags |= ACTOR_MOVED;
        actor->pos.x = actor->pos.x + d.x;
        actor->pos.y = actor->pos.y + d.y;
        actor->pos.z = actor->pos.z + d.z;
    }
    b->start.x = b->pos.x;
    b->start.y = b->pos.y;
    b->start.z = b->pos.z;
}
