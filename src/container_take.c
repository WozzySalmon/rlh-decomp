/* container_take 0x100778: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the receipt type
 * word is stored through a void * lvalue, leaving the int alias set; the item count store no longer chains to it
 * and the scheduler emits the receipt address before the decrement, as in the original).
 * Gives the taker the container's items (all at once, or one of each in the
 * one-at-a-time mode, noting them in the receipt), shows the receipt, sets/clears its output triggers, tells
 * the receiver (message 0x42) once, and sets the container's state (re-armed, closed for good, or re-opening). */
#include "container.h"

void container_take(Actor *container, Actor *taker)
{
    ContainerData *d = CONTAINER_DATA(container);
    ContainerItem *items = d->items;
    int more = 0;
    int i;
    unsigned int n;
    int t;
    Actor *target;

    if (d->one_at_a_time)
        memset(container_receipt, 0, sizeof(container_receipt));
    for (i = 0; i < 6; i++) {
        ContainerItem *item = (ContainerItem *)((int)i * 8 + (int)items);
        int type = item->type;

        if (type == 0 || controlled_actor->kind != 5)
            continue;
        if (!d->one_at_a_time) {
            n = 0;
            if (n < (unsigned int)item->count) {
                do {
                    n++;
                    player_add_inventory_item((Player *)controlled_actor, (Weapon *)item_spawn(type));
                } while (n < (unsigned int)items[i].count);
            }
        } else if (item->count != 0) {
            player_add_inventory_item((Player *)controlled_actor, (Weapon *)item_spawn(type));
            t = item->type;
            item->count--;
            container_receipt[i].count = 1;
            /* The type word is written through a pointer lvalue so this store leaves the int alias set. As an int
             * store it shares the item count store's chain, and the scheduler then emits the decrement first;
             * the original emits the receipt address first (verified: the match check). The bits stored are the same. */
            *(void **)&container_receipt[i].type = (void *)t;
            if (item->count != 0)
                more = 1;
        }
    }
    if (!d->one_at_a_time)
        receipt_show(items, 6);
    else
        receipt_show(container_receipt, 6);
    trigger_set(d->output_set, 1);
    trigger_set(d->output_clear, 0);
    if (d->pending_decl != -1 && d->receiver_decl != -1) {
        target = actor_by_decl_index(d->receiver_decl);
        if (target) {
            actor_send_message(target, 0, 0x42, 0, 0);
            d->pending_decl = -1;
        }
    }
    if (d->exclusive != 0) {
        ACTOR_STATE(container) = CONTAINER_IDLE;
        if (container->model)
            actor_start_clip(container, 0x68, 8);
    } else {
        if (d->one_at_a_time && more)
            ACTOR_STATE(container) = CONTAINER_IDLE;
        else
            ACTOR_STATE(container) = CONTAINER_EMPTY;
    }
}
