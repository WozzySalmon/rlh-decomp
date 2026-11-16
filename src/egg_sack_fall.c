/* egg_sack_fall 0x12e660: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the kind data base
 * built once off ACTOR_DATA, the two position vectors copied a component at a time (the original's unread vector
 * slot between land and target) and the height/timer arms in the original's order).
 * Moves a falling egg sack one step under gravity (gravity * 9.8 / 30 off its speed each update, half of it taken
 * off the step), counts its fall time down by 1/30, and ends in state 6 when it would reach the player's height
 * (placing it 0.1 below that) or its time runs out (inferred from the port's notes; the arithmetic verified). */
#include "egg.h"
#include "player.h"

void egg_sack_fall(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    float dv = *(float *)(d + 0x24) * 0.32666668f;   /* EggSack.gravity */
    float vy = *(float *)(d + 0x4c);                 /* EggSack.fall_speed */
    RwV3d step;
    RwV3d pos;
    RwV3d next;
    RwV3d land;
    RwV3d spare;                 /* the original's frame reserves a vector slot here that no word reads or writes (inferred from the frame size and the locals' slots) */
    RwV3d target;
    RwV3d *p;
    RwV3d *t;

    step.x = 0.0f;
    step.z = 0.0f;
    step.y = vy * (1.0f / 30.0f) - (dv * 0.5f) * (1.0f / 30.0f);
    *(float *)(d + 0x4c) = vy - dv;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    next.x = pos.x + step.x;
    next.y = pos.y + step.y;
    next.z = pos.z + step.z;
    *(float *)(d + 0x5c) = *(float *)(d + 0x5c) - 1.0f / 30.0f;   /* EggSack.fall_time */
    t = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    target.x = t->x;
    target.y = t->y;
    target.z = t->z;
    if (next.y <= target.y) {
        ACTOR_STATE(actor) = 6;
        land.x = next.x;
        land.z = next.z;
        land.y = target.y - 0.1f;
        actor_set_body_position(actor, &land);
    } else if (*(float *)(d + 0x5c) <= 0.0f) {
        ACTOR_STATE(actor) = 6;
    } else {
        actor_set_body_position(actor, &next);
    }
}
