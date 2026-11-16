/* special_item_update 0x141ae0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the two matrices
 * are declared frame-first (sp+0, joint at sp+64) and the type is read off the kind's data record at +0x0c
 * (actor+0x174), as the original's addiu a0,actor,360 with lw 12(a0)/44(a0) shows).
 * A type 0x117 item that is switched on and held tells every kind-7 actor in a 4-unit, 90-degree cone from its
 * joint message 10; then runs item_update. */
#include "item.h"
#include "actor_kind.h"
#include "actor_update.h"
#include "attach.h"
#include "light.h"

void special_item_update(Actor *actor)
{
    SpecialItemData *s = (SpecialItemData *)(ACTOR_DATA(actor));

    /* The original reads the template type off this base, at +0x0c (actor +0x174, inventory.h), not Actor.type. */
    if (s->template_type == 0x117 && s->on) {
        Actor *holder = actor->attach ? ((Actor **)actor->attach)[4] : 0;

        if (holder) {
            RwMatrix frame, joint;
            ActorQuery query;
            Actor *found;

            actor_joint_world_matrix(actor, 2, &joint);
            frame_set_matrix(&joint, &frame);
            actor_query_around(&query, actor->attach ? ((Actor **)actor->attach)[4] : 0, 4.0f, 90.0f);
            actor_query_set_filter(&query, 4);
            actor_query_set_kind(&query, KIND_CREATURE);
            actor_query_set_field_28(&query, 0x19);
            while ((found = actor_query_iterate(&query)) != 0) {
                int data[3];

                data[0] = 0;
                data[2] = 0;
                data[1] = 0xf;
                actor_send_message(found, actor->attach ? ((Actor **)actor->attach)[4] : 0, MSG_HIT, (int)data, 0);
            }
        }
    }
    item_update(actor);
}
