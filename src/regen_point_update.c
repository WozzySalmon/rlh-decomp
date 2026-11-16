/* regen_point_update 0x12d8a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * A regen point (verified: disassembly; roles inferred from the port's note). Every update it finds the characters
 * (class bit 4) within the radius at data +0x14 of its position and sends each message 0x21 with this update's share
 * of the amount at data +0x18: amount / 30, plus the remainder (amount % 30) on the updates where update_counter
 * is a multiple of 30. */
#include "spawner.h"
#include "screen.h"
#include "attach.h"

void regen_point_update(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    int amount = *(int *)(d + 0x18);
    int share = amount / 30;
    RwV3d centre;
    ActorQuery query;
    RwV3d *p;
    Actor *found;

    if (update_counter % 30u == 0)
        share += amount % 30;
    if (actor->attach)
        p = actor_target_position(actor->attach);
    else
        p = &actor->pos;
    centre.x = p->x;
    centre.y = p->y;
    centre.z = p->z;
    actor_query_init_ret(&query, (int)actor, &centre, *(float *)(d + 0x14), 0.0f);
    actor_query_set_filter(&query, 4);
    while ((found = actor_query_iterate(&query)) != 0)
        actor_send_message(found, actor, MSG_HEAL, share, 0);
}
