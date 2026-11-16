/* container_take 0x100778: gives the taker the container's items (all at once, or one of each in the
 * one-at-a-time mode, noting them in the receipt), shows the receipt, sets/clears its output triggers, tells
 * the receiver (message 0x42) once, and sets the container's state (re-armed, closed for good, or re-opening). */
#include "container.h"
#include "actor_kind.h"

void container_take(Actor *container, Actor *taker)
{
    ContainerData *d = CONTAINER_DATA(container);
    int more = 0;
    int i;
    unsigned int n;
    Actor *target;

    if (d->one_at_a_time)
        memset(container_receipt, 0, sizeof(container_receipt));
    for (i = 0; i < 6; i++) {
        ContainerItem *item = &d->items[i];
        int type = item->type;

        if (type == 0 || controlled_actor->kind != KIND_PLAYER)
            continue;
        if (!d->one_at_a_time) {
            n = 0;
            if (item->count != 0) {
                do {
                    n++;
                    player_add_inventory_item((Player *)controlled_actor, (Weapon *)item_spawn(type));
                } while (n < (unsigned int)item->count);
            }
        } else if (item->count != 0) {
            player_add_inventory_item((Player *)controlled_actor, (Weapon *)item_spawn(type));
            type = item->type;
            item->count--;
            container_receipt[i].count = 1;
            container_receipt[i].type = type;
            if (item->count != 0)
                more = 1;
        }
    }
    if (!d->one_at_a_time)
        receipt_show(d->items, 6);
    else
        receipt_show(container_receipt, 6);
    trigger_set(d->output_set, 1);
    trigger_set(d->output_clear, 0);
    if (d->pending_decl != -1 && d->receiver_decl != -1) {
        target = actor_by_decl_index(d->receiver_decl);
        if (target) {
            actor_send_message(target, 0, MSG_LOOK_AT, 0, 0);
            d->pending_decl = -1;
        }
    }
    if (d->exclusive == 0) {
        if (d->one_at_a_time && more)
            ACTOR_STATE(container) = CONTAINER_IDLE;
        else
            ACTOR_STATE(container) = CONTAINER_EMPTY;
    } else {
        ACTOR_STATE(container) = CONTAINER_IDLE;
        if (container->model)
            actor_start_clip(container, 0x68, 8);
    }
}
