/* actor_integrate 0x18d2a0: moves an actor by its velocity (x 1/30 when flags & 0x40000000), flags it moved, updates the actor grid when its position changed and finds its world section again (kind 0xb never; doors and kind 0x36 only while door_state is -1). A velocity component under 1e-6 is zeroed. */
#include "actor_update.h"
#include "path.h"
#include "system.h"

#define VELOCITY_MIN 1e-6    /* a double (verified: 0x3eb0c6f7a0b5ed8d) */
#define ACTOR_SLOW_STEP 0x40000000   /* velocity is per second: scale by 1/30 (inferred) */
#define KIND_DOOR 9
#define KIND_NO_SECTION 0xb
#define KIND_DOOR_LIKE 0x36
#define MODEL_NO_SECTION 0x288   /* a model that never looks up its section (verified use) */

static float fabs_f(float x)
{
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

void actor_integrate(Actor *actor)
{
    RwV3d *p, probe;
    int looks_up, zeros, kind, moved_none;
    float vy;

    if (!(actor->flags2 & 0x40000)) {
        p = &actor->pos;
        if (actor->attach)
            p = actor_target_position(actor->attach);
        actor->last_pos = *p;
    } else {
        actor->flags2 &= ~0x40000;
    }
    p = &actor->pos;
    if (actor->attach)
        p = actor_target_position(actor->attach);
    probe = *p;
    if (actor->attach)
        vy = ((float *)path_point_position(actor->attach))[5];
    else
        vy = actor->body_pos.y;
    probe.y = probe.y + (vy >= 0.0f ? 1.0f : -1.0f);

    kind = actor->kind;
    looks_up = 1;
    if (kind == KIND_DOOR || kind == KIND_DOOR_LIKE)
        looks_up = ACTOR_DOOR_STATE(actor) == -1;
    if (actor->model == MODEL_NO_SECTION)
        looks_up = 0;

    zeros = 0;
    if ((double)fabs_f(actor->velocity.x) < VELOCITY_MIN) {
        actor->velocity.x = 0.0f;
        zeros = 1;
    }
    if ((double)fabs_f(actor->velocity.y) < VELOCITY_MIN) {
        actor->velocity.y = 0.0f;
        zeros++;
    }
    if ((double)fabs_f(actor->velocity.z) < VELOCITY_MIN) {
        actor->velocity.z = 0.0f;
        zeros++;
    }
    moved_none = 0;
    if (zeros == 3) {
        moved_none = 1;
    } else {
        if (actor->flags & ACTOR_SLOW_STEP) {
            RwV3d step;
            step.x = actor->velocity.x * 0.033333335f;
            step.z = actor->velocity.z * 0.033333335f;
            step.y = actor->velocity.y * 0.033333335f;
            actor->pos.x = actor->pos.x + step.x;
            actor->flags |= ACTOR_MOVED;
            actor->pos.y = actor->pos.y + step.y;
            actor->pos.z = actor->pos.z + step.z;
        } else {
            actor->flags |= ACTOR_MOVED;
            actor->pos.x = actor->pos.x + actor->velocity.x;
            actor->pos.y = actor->pos.y + actor->velocity.y;
            actor->pos.z = actor->pos.z + actor->velocity.z;
        }
        p = &actor->pos;
        if (actor->attach)
            p = actor_target_position(actor->attach);
        if (!(p->x == actor->last_pos.x && p->y == actor->last_pos.y && p->z == actor->last_pos.z)) {
            actor_grid_move(&actor_grid, actor);
            if (actor->kind == KIND_NO_SECTION)
                return;
            if (looks_up)
                ACTOR_WORLD_SECTION(actor) = world_section_at_fn(&probe, ACTOR_WORLD_SECTION(actor));
            return;
        }
        moved_none = 1;
    }
    if (moved_none) {
        if (ACTOR_WORLD_SECTION(actor) != -1)
            return;
        if (actor->kind == KIND_NO_SECTION)
            return;
        if (looks_up)
            ACTOR_WORLD_SECTION(actor) = world_section_at_fn(&probe, -1);
    }
}
