/* special_item_update 0x141ae0: a type 0x117 item that is switched on and held tells every kind-7 actor in a 4-unit, 90-degree cone from its joint message 10; then runs item_update. */
#include "item.h"
#include "actor_update.h"
#include "attach.h"
#include "light.h"

void special_item_update(Actor *actor)
{
    SpecialItemData *s = (SpecialItemData *)((char *)actor + 0x168);

    if (actor->type == 0x117 && s->on) {
        Actor *holder = actor->attach ? ((Actor **)actor->attach)[4] : 0;

        if (holder) {
            RwMatrix joint, frame;
            ActorQuery query;
            Actor *found;

            actor_joint_world_matrix(actor, 2, &joint);
            frame_set_matrix(&joint, &frame);
            actor_query_around(&query, actor->attach ? ((Actor **)actor->attach)[4] : 0, 4.0f, 90.0f);
            actor_query_set_filter(&query, 4);
            actor_query_set_kind(&query, 7);
            actor_query_set_field_28(&query, 0x19);
            while ((found = actor_query_iterate(&query)) != 0) {
                int data[3];

                data[0] = 0;
                data[2] = 0;
                data[1] = 0xf;
                actor_send_message(found, actor->attach ? ((Actor **)actor->attach)[4] : 0, 10, (int)data, 0);
            }
        }
    }
    item_update(actor);
}
