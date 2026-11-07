/* egg_sack_fall 0x12e660: moves a falling egg sack one step under gravity (gravity * 9.8 / 30 off its speed each update, half of it taken off the step), counts its fall time down by 1/30, and ends in state 6 when it would reach the player's height (placing it 0.1 below that) or its time runs out (inferred from the port's notes; the arithmetic verified). */
#include "egg.h"
#include "player.h"

void egg_sack_fall(Actor *actor)
{
    EggSack *sack = (EggSack *)actor;
    float dv = sack->gravity * 0.32666668f;
    float vy = sack->fall_speed;
    RwV3d step;
    RwV3d next;
    RwV3d *pos;
    RwV3d *target;

    step.x = 0.0f;
    step.z = 0.0f;
    step.y = vy * (1.0f / 30.0f) - (dv * 0.5f) * (1.0f / 30.0f);
    sack->fall_speed = vy - dv;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    next.x = pos->x + step.x;
    next.y = pos->y + step.y;
    next.z = pos->z + step.z;
    sack->fall_time = sack->fall_time - 1.0f / 30.0f;
    target = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    if (next.y <= target->y) {
        RwV3d land;

        sack->state = 6;
        land.x = next.x;
        land.z = next.z;
        land.y = target->y - 0.1f;
        actor_set_body_position(actor, &land);
    } else if (sack->fall_time <= 0.0f) {
        sack->state = 6;
    } else {
        actor_set_body_position(actor, &next);
    }
}
