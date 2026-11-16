/* shield_recharge_update 0x12fe48: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * A shield recharger charges the actors near it (verified: disassembly; roles inferred from the port's note). While its
 * charge (the 16-bit hit points, actor +0x26c) is above 1, it searches for actors of kind 0x39 within the radius at data +0x20
 * and sends each message 33 with its share of the rate in data +0x1c (points a second): update_counter % 30 spreads the
 * rate over the 30 frames of a second, giving the difference of the whole points reached at this frame and the one before. */
#include "gameplay.h"
#include "actor_kind.h"
#include "actor_update.h"
#include "screen.h"

void shield_recharge_update(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    Actor *other;
    RwV3d position;
    ActorQuery query;
    RwV3d *p;
    int frame;
    int amount;

    if (ACTOR_HEALTH(actor) < 2)
        return;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    position.x = p->x;
    position.y = p->y;
    position.z = p->z;
    actor_query_init_ret(&query, (int)actor, &position, *(float *)(d + 0x20), 0.0f);
    actor_query_set_kind(&query, KIND_SHIELD);
    while ((other = actor_query_iterate(&query)) != 0) {
        frame = update_counter % 30;
        if (frame > 0) {
            float now = (float)frame * FRAME_TIME * (float)*(int *)(d + 0x1c);
            float before = (float)(frame - 1) * FRAME_TIME * (float)*(int *)(d + 0x1c);

            amount = (int)(now - (float)(int)before);
        } else {
            amount = (int)((float)*(int *)(d + 0x1c) * FRAME_TIME);
        }
        actor_send_message(other, actor, MSG_HEAL, amount, 0);
    }
}
